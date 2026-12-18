/*
 * 05-Display-Texto-MoobTech - CH32V003F4P6 (TSSOP20)
 * MoobTech Solutions
 *
 * Teste do display triplo da fonte Stetsom 60A: rola o texto
 * "MOOBTECH" nos 3 digitos, da direita para a esquerda.
 * Usa o mesmo mapa de pinos corrigido do projeto 04:
 *  SEG_A=PD4(1)  SEG_B=PC3(13) SEG_C=PC7(17) SEG_D=PC5(15)
 *  SEG_E=PC6(16) SEG_F=PC0(10) SEG_G=PC4(14)
 *  CEN=PC2(12)   DEZ=PC1(11)   UN=PA1(5)     LED=PD2(19)
 * Segmentos e digitos ativos em nivel baixo (anodo comum / BC807).
 * O ponto decimal acende junto com o digito do meio (ligado ao DEZ).
 */

#include "debug.h"

/* Tempo de cada passo da rolagem, em ciclos de multiplexacao.
 * Um ciclo completo (3 digitos x 2 ms) = 6 ms. 60 ciclos = 360 ms. */
#define CICLOS_POR_PASSO 60

/* Letras em 7 segmentos: bits 0..6 = A,B,C,D,E,F,G. 1 = aceso. */
#define LETRA_M 0x35 /* A C E F       */
#define LETRA_O 0x3F /* A B C D E F   */
#define LETRA_B 0x7C /* C D E F G (b) */
#define LETRA_T 0x78 /* D E F G   (t) */
#define LETRA_E 0x79 /* A D E F G     */
#define LETRA_C 0x39 /* A D E F       */
#define LETRA_H 0x76 /* B C E F G     */
#define ESPACO  0x00

/* Texto com espacos nas pontas para entrar e sair por completo */
static const uint8_t texto[] = {
    ESPACO, ESPACO, ESPACO,
    LETRA_M, LETRA_O, LETRA_O, LETRA_B,
    LETRA_T, LETRA_E, LETRA_C, LETRA_H,
    ESPACO, ESPACO, ESPACO
};
#define TAMANHO_TEXTO (sizeof(texto) / sizeof(texto[0]))

static void GPIO_Config(void)
{
    GPIO_InitTypeDef g = {0};

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA |
                           RCC_APB2Periph_GPIOC |
                           RCC_APB2Periph_GPIOD, ENABLE);

    g.GPIO_Speed = GPIO_Speed_10MHz;
    g.GPIO_Mode  = GPIO_Mode_Out_PP;

    g.GPIO_Pin = GPIO_Pin_1;                 /* PA1 = UN */
    GPIO_Init(GPIOA, &g);
    GPIO_SetBits(GPIOA, GPIO_Pin_1);

    g.GPIO_Pin = GPIO_Pin_0 |                /* PC0=F        */
                 GPIO_Pin_1 | GPIO_Pin_2 |   /* PC1=DEZ PC2=CEN */
                 GPIO_Pin_3 | GPIO_Pin_4 |   /* PC3=B   PC4=G   */
                 GPIO_Pin_5 | GPIO_Pin_6 |   /* PC5=D   PC6=E   */
                 GPIO_Pin_7;                 /* PC7=C           */
    GPIO_Init(GPIOC, &g);
    GPIO_SetBits(GPIOC, g.GPIO_Pin);

    g.GPIO_Pin = GPIO_Pin_2 |                /* PD2 = LED */
                 GPIO_Pin_4;                 /* PD4 = A   */
    GPIO_Init(GPIOD, &g);
    GPIO_SetBits(GPIOD, g.GPIO_Pin);
}

/* Mostra os segmentos em um digito: 0=CEN, 1=DEZ, 2=UN.
 * Apaga todos os digitos antes de trocar os segmentos. */
static void MostrarDigito(uint8_t digito, uint8_t segmentos)
{
    GPIO_SetBits(GPIOC, GPIO_Pin_1 | GPIO_Pin_2); /* DEZ e CEN off */
    GPIO_SetBits(GPIOA, GPIO_Pin_1);              /* UN off        */

    GPIO_WriteBit(GPIOD, GPIO_Pin_4, (segmentos & 0x01) ? Bit_RESET : Bit_SET); /* A */
    GPIO_WriteBit(GPIOC, GPIO_Pin_3, (segmentos & 0x02) ? Bit_RESET : Bit_SET); /* B */
    GPIO_WriteBit(GPIOC, GPIO_Pin_7, (segmentos & 0x04) ? Bit_RESET : Bit_SET); /* C */
    GPIO_WriteBit(GPIOC, GPIO_Pin_5, (segmentos & 0x08) ? Bit_RESET : Bit_SET); /* D */
    GPIO_WriteBit(GPIOC, GPIO_Pin_6, (segmentos & 0x10) ? Bit_RESET : Bit_SET); /* E */
    GPIO_WriteBit(GPIOC, GPIO_Pin_0, (segmentos & 0x20) ? Bit_RESET : Bit_SET); /* F */
    GPIO_WriteBit(GPIOC, GPIO_Pin_4, (segmentos & 0x40) ? Bit_RESET : Bit_SET); /* G */

    if (digito == 0)      GPIO_ResetBits(GPIOC, GPIO_Pin_2); /* CEN */
    else if (digito == 1) GPIO_ResetBits(GPIOC, GPIO_Pin_1); /* DEZ */
    else                  GPIO_ResetBits(GPIOA, GPIO_Pin_1); /* UN  */
}

int main(void)
{
    uint8_t posicao = 0;
    uint16_t ciclo = 0;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    SystemCoreClockUpdate();
    Delay_Init();
    GPIO_Config();

    /* LED de TENSAO aceso durante o teste (PD2 = 0) */
    GPIO_ResetBits(GPIOD, GPIO_Pin_2);

    while (1) {
        MostrarDigito(0, texto[posicao]);
        Delay_Ms(2);
        MostrarDigito(1, texto[posicao + 1]);
        Delay_Ms(2);
        MostrarDigito(2, texto[posicao + 2]);
        Delay_Ms(2);

        if (++ciclo >= CICLOS_POR_PASSO) {
            ciclo = 0;
            posicao++;
            if (posicao > TAMANHO_TEXTO - 3) posicao = 0;
        }
    }
}
