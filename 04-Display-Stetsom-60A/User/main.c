/*
 * 04-Display-Stetsom-60A - CH32V003F4P6 (TSSOP20) no lugar do STM8S003F3P6
 * MoobTech Solutions
 * VERSAO 1.0.0 (basica, 2026-12-18): animacao MOOBTECH ao ligar,
 * voltimetro calibrado (CAL_TENSAO 1012), amperimetro utilizavel
 * com oscilacao a ajustar, ponto decimal original ligado ao DEZ.
 *
 * Reproduz a funcao original do display da fonte Stetsom 60A:
 *  - Display triplo azul de anodo comum, multiplexado (CEN/DEZ/UN),
 *    ponto decimal fixo no digito do meio (formato XX.X).
 *  - Alterna automaticamente tensao (3 s) e corrente (3 s),
 *    com os LEDs LD4 (TENSAO) e LD3 (CORRENTE).
 *
 * Mapa de pinos (numero do pino igual ao STM8S original):
 *  1  PD4  SEG_A      11 PC1  DEZ (era PB5)
 *  2  PD5  (sem uso)  12 PC2  CEN (era PB4)
 *  3  PD6  AD0        13 PC3  SEG_B
 * 10  PC0  SEG_F (era PA3)
 *  4  PD7  NRST       14 PC4  SEG_G
 *  5  PA1  UN         15 PC5  SEG_D
 *  7  GND             16 PC6  SEG_E
 *  8  PD0  (era VCAP: REMOVER o capacitor C47 da placa!)
 *  9  VDD  +5V        17 PC7  SEG_C
 * 18  PD1  SWIO       19 PD2  LED tensao/corrente
 *                     20 PD3  AD1 (voltimetro)
 *
 * Conversoes:
 *  Tensao: divisor 3K3/1K sobre +12V -> V = AD1 x 4,3
 *  Corrente: shunt 0,00235 ohm + CS30AL (ganho 20)
 *            -> AD0 = 0,047 V/A -> I = AD0 / 0,047
 *  ADC de 10 bits com referencia de 5V (VDD).
 */

#include "debug.h"

#define VERSAO "1.0.0"

/* MODO_TESTE 1 = display fixo em 8.8.8 para conferir todos os
 * segmentos e os LEDs, sem ler o ADC. Voltar para 0 no uso normal. */
#define MODO_TESTE 0

/* Ajustes de calibracao (multiplicar por 1000 = sem ajuste) */
#define CAL_TENSAO   1012 /* calibrado 2026-12-18: display 13.8/13.9, multimetro 14.4 */
#define CAL_CORRENTE 1000

/* Tempo de cada grandeza no display, em ciclos de multiplexacao.
 * Um ciclo completo (3 digitos x 2 ms) = 6 ms. 500 ciclos = 3 s. */
#define CICLOS_POR_GRANDEZA 500

/* Segmentos: bits 0..6 = A,B,C,D,E,F,G. 1 = aceso. */
static const uint8_t digitos[10] = {
    0x3F, /* 0 */
    0x06, /* 1 */
    0x5B, /* 2 */
    0x4F, /* 3 */
    0x66, /* 4 */
    0x6D, /* 5 */
    0x7D, /* 6 */
    0x07, /* 7 */
    0x7F, /* 8 */
    0x6F  /* 9 */
};

static void GPIO_Config(void)
{
    GPIO_InitTypeDef g = {0};

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA |
                           RCC_APB2Periph_GPIOC |
                           RCC_APB2Periph_GPIOD, ENABLE);

    /* Saidas push-pull: segmentos, digitos e LED.
     * Nivel inicial 1 = tudo apagado (anodo comum / PNP). */
    g.GPIO_Speed = GPIO_Speed_10MHz;
    g.GPIO_Mode  = GPIO_Mode_Out_PP;

    g.GPIO_Pin = GPIO_Pin_1;                 /* PA1 = UN */
    GPIO_Init(GPIOA, &g);
    GPIO_SetBits(GPIOA, GPIO_Pin_1);

    g.GPIO_Pin = GPIO_Pin_0 |                /* PC0=F (era PA3) */
                 GPIO_Pin_1 | GPIO_Pin_2 |   /* PC1=DEZ PC2=CEN */
                 GPIO_Pin_3 | GPIO_Pin_4 |   /* PC3=B   PC4=G   */
                 GPIO_Pin_5 | GPIO_Pin_6 |   /* PC5=D   PC6=E   */
                 GPIO_Pin_7;                 /* PC7=C           */
    GPIO_Init(GPIOC, &g);
    GPIO_SetBits(GPIOC, g.GPIO_Pin);

    g.GPIO_Pin = GPIO_Pin_2 |                /* PD2 = LED */
                 GPIO_Pin_4;                  /* PD4=A */
    GPIO_Init(GPIOD, &g);
    GPIO_SetBits(GPIOD, g.GPIO_Pin);

    /* Entradas analogicas: PD6 = AD0 (corrente), PD3 = AD1 (tensao) */
    g.GPIO_Mode = GPIO_Mode_AIN;
    g.GPIO_Pin  = GPIO_Pin_3 | GPIO_Pin_6;
    GPIO_Init(GPIOD, &g);
}

static void ADC_Config(void)
{
    ADC_InitTypeDef a = {0};

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);
    RCC_ADCCLKConfig(RCC_PCLK2_Div8);

    ADC_DeInit(ADC1);
    a.ADC_Mode               = ADC_Mode_Independent;
    a.ADC_ScanConvMode       = DISABLE;
    a.ADC_ContinuousConvMode = DISABLE;
    a.ADC_ExternalTrigConv   = ADC_ExternalTrigConv_None;
    a.ADC_DataAlign          = ADC_DataAlign_Right;
    a.ADC_NbrOfChannel       = 1;
    ADC_Init(ADC1, &a);

    ADC_Cmd(ADC1, ENABLE);
    ADC_ResetCalibration(ADC1);
    while (ADC_GetResetCalibrationStatus(ADC1)) {}
    ADC_StartCalibration(ADC1);
    while (ADC_GetCalibrationStatus(ADC1)) {}
}

/* Le um canal do ADC com media de 16 amostras */
static uint16_t ADC_LerMedia(uint8_t canal)
{
    uint32_t soma = 0;
    uint8_t i;

    for (i = 0; i < 16; i++) {
        ADC_RegularChannelConfig(ADC1, canal, 1, ADC_SampleTime_241Cycles);
        ADC_SoftwareStartConvCmd(ADC1, ENABLE);
        while (!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC)) {}
        soma += ADC_GetConversionValue(ADC1);
    }
    return (uint16_t)(soma >> 4);
}

/* Acende um digito (0=CEN, 1=DEZ, 2=UN) com o padrao de segmentos.
 * Segmento e digito ativos em nivel baixo. */
static void MostrarDigito(uint8_t posicao, uint8_t segmentos)
{
    GPIO_InitTypeDef g = {0};
    g.GPIO_Speed = GPIO_Speed_10MHz;

    /* Digitos inativos em alta impedancia (entrada flutuante), nao em
     * nivel alto: com a base do BC807 em 5V, a juncao base-coletor
     * alimenta o anodo comum do digito inativo e acende o ponto
     * decimal dele por parasitismo (ponto da unidade aceso junto). */
    g.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    g.GPIO_Pin  = GPIO_Pin_1 | GPIO_Pin_2;   /* PC1=DEZ PC2=CEN */
    GPIO_Init(GPIOC, &g);
    g.GPIO_Pin  = GPIO_Pin_1;                /* PA1=UN */
    GPIO_Init(GPIOA, &g);
    Delay_Us(200); /* blanking contra ghosting */

    /* Segmentos: bit 1 = aceso = pino em 0 */
    GPIO_WriteBit(GPIOD, GPIO_Pin_4, (segmentos & 0x01) ? Bit_RESET : Bit_SET); /* A */
    GPIO_WriteBit(GPIOC, GPIO_Pin_3, (segmentos & 0x02) ? Bit_RESET : Bit_SET); /* B */
    GPIO_WriteBit(GPIOC, GPIO_Pin_7, (segmentos & 0x04) ? Bit_RESET : Bit_SET); /* C */
    GPIO_WriteBit(GPIOC, GPIO_Pin_5, (segmentos & 0x08) ? Bit_RESET : Bit_SET); /* D */
    GPIO_WriteBit(GPIOC, GPIO_Pin_6, (segmentos & 0x10) ? Bit_RESET : Bit_SET); /* E */
    GPIO_WriteBit(GPIOC, GPIO_Pin_0, (segmentos & 0x20) ? Bit_RESET : Bit_SET); /* F */
    GPIO_WriteBit(GPIOC, GPIO_Pin_4, (segmentos & 0x40) ? Bit_RESET : Bit_SET); /* G */

    /* Ponto decimal ligado ao DEZ pelo R27 (projeto original):
     * acende junto com a dezena nos dois modos. */

    /* Liga so o digito escolhido: saida push-pull em 0 na base do BC807 */
    g.GPIO_Mode = GPIO_Mode_Out_PP;
    if (posicao == 0) {          /* CEN */
        g.GPIO_Pin = GPIO_Pin_2;
        GPIO_Init(GPIOC, &g);
        GPIO_ResetBits(GPIOC, GPIO_Pin_2);
    } else if (posicao == 1) {   /* DEZ */
        g.GPIO_Pin = GPIO_Pin_1;
        GPIO_Init(GPIOC, &g);
        GPIO_ResetBits(GPIOC, GPIO_Pin_1);
    } else {                     /* UN */
        g.GPIO_Pin = GPIO_Pin_1;
        GPIO_Init(GPIOA, &g);
        GPIO_ResetBits(GPIOA, GPIO_Pin_1);
    }
}

/* Animacao de ligacao: rola "MOOBTECH" uma vez nos 3 digitos.
 * Letras em 7 segmentos: bits 0..6 = A,B,C,D,E,F,G. */
static void Animacao_MoobTech(void)
{
    static const uint8_t texto[] = {
        0x00, 0x00, 0x00,             /* espacos */
        0x35, 0x3F, 0x3F, 0x7C,       /* M O O b */
        0x78, 0x79, 0x39, 0x76,       /* t E C H */
        0x00, 0x00, 0x00              /* espacos */
    };
    uint8_t posicao;
    uint16_t ciclo;

    GPIO_ResetBits(GPIOD, GPIO_Pin_2); /* LED TENSAO aceso */

    for (posicao = 0; posicao <= sizeof(texto) - 3; posicao++) {
        for (ciclo = 0; ciclo < 50; ciclo++) { /* ~300 ms por passo */
            MostrarDigito(0, texto[posicao]);
            Delay_Ms(2);
            MostrarDigito(1, texto[posicao + 1]);
            Delay_Ms(2);
            MostrarDigito(2, texto[posicao + 2]);
            Delay_Ms(2);
        }
    }
}

int main(void)
{
    uint16_t adc_tensao, adc_corrente;
    uint16_t valor = 0;          /* valor em decimos: 144 = 14.4 */
    uint8_t  mostra_corrente = 0;
    uint16_t ciclo = 0;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    SystemCoreClockUpdate();
    Delay_Init();

    GPIO_Config();
    ADC_Config();
    Animacao_MoobTech(); /* rola MOOBTECH ao ligar, depois operacao normal */

#if MODO_TESTE
    while (1) {
        /* LED alterna a cada ~3 s: 0 = TENSAO, 1 = CORRENTE */
        GPIO_WriteBit(GPIOD, GPIO_Pin_2,
                      ((ciclo / CICLOS_POR_GRANDEZA) % 2) ? Bit_SET : Bit_RESET);

        MostrarDigito(0, digitos[8]);
        Delay_Ms(2);
        MostrarDigito(1, digitos[8]);
        Delay_Ms(2);
        MostrarDigito(2, digitos[8]);
        Delay_Ms(2);

        ciclo++;
    }
#endif

    while (1) {
        /* A cada ~0,5 s (83 ciclos) atualiza as leituras */
        if ((ciclo % 83) == 0) {
            adc_tensao   = ADC_LerMedia(ADC_Channel_4); /* PD3 = AD1 */
            adc_corrente = ADC_LerMedia(ADC_Channel_6); /* PD6 = AD0 */

            if (mostra_corrente) {
                /* I (decimos de A) = adc x 5 / 0,047 x 10 / 1023 */
                valor = (uint16_t)(((uint32_t)adc_corrente * 1064 * CAL_CORRENTE / 1000 + 511) / 1023);
            } else {
                /* V (decimos de V) = adc x 5 x 4,3 x 10 / 1023 */
                valor = (uint16_t)(((uint32_t)adc_tensao * 215 * CAL_TENSAO / 1000 + 511) / 1023);
            }
            if (valor > 999) valor = 999;
        }

        /* LED: 0 = LD4 TENSAO, 1 = LD3 CORRENTE */
        GPIO_WriteBit(GPIOD, GPIO_Pin_2, mostra_corrente ? Bit_SET : Bit_RESET);

        /* Multiplexacao: CEN, DEZ, UN - 2 ms cada */
        MostrarDigito(0, (valor >= 100) ? digitos[valor / 100] : 0x00);
        Delay_Ms(2);
        MostrarDigito(1, digitos[(valor / 10) % 10]);
        Delay_Ms(2);
        MostrarDigito(2, digitos[valor % 10]);
        Delay_Ms(2);

        /* Alterna tensao/corrente a cada 3 s */
        if (++ciclo >= CICLOS_POR_GRANDEZA) {
            ciclo = 0;
            mostra_corrente = !mostra_corrente;
        }
    }
}
