#include "debug.h"

/*
 * USART com printf - CH32V003F4P6 (placa EVT-R0)
 * TX do MCU no PD5 -> RX do WCH-LinkE (115200 8N1).
 * Mantem o blink no PD0 (jumper PD0 -> LED1) e imprime um contador.
 */

int main(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    uint32_t contador = 0;

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    SystemCoreClockUpdate();
    Delay_Init();
    USART_Printf_Init(115200);

    printf("\r\nMoobTech Solutions - CH32V003F4P6\r\n");
    printf("SystemClk: %u Hz\r\n", (unsigned int)SystemCoreClock);
    printf("ChipID: %08x\r\n", (unsigned int)DBGMCU_GetCHIPID());

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitStructure);

    while (1)
    {
        GPIO_SetBits(GPIOD, GPIO_Pin_0);
        printf("contador: %u - LED ligado\r\n", (unsigned int)contador);
        Delay_Ms(500);

        GPIO_ResetBits(GPIOD, GPIO_Pin_0);
        printf("contador: %u - LED desligado\r\n", (unsigned int)contador);
        Delay_Ms(500);

        contador++;
    }
}
