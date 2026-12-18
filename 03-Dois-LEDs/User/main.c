#include "debug.h"

/*
 * Dois LEDs alternando - CH32V003F4P6 (placa EVT-R0)
 * Jumper do PD0 para o LED1 e jumper do PC0 para o LED2
 * no header de LEDs da placa.
 * LED1 e LED2 piscam alternados a cada 250 ms.
 */

int main(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    SystemCoreClockUpdate();
    Delay_Init();

    /* LED1 no PD0 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitStructure);

    /* LED2 no PC0 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);

    while (1)
    {
        GPIO_SetBits(GPIOD, GPIO_Pin_0);    /* LED1 ligado  */
        GPIO_ResetBits(GPIOC, GPIO_Pin_0);  /* LED2 desligado */
        Delay_Ms(250);

        GPIO_ResetBits(GPIOD, GPIO_Pin_0);  /* LED1 desligado */
        GPIO_SetBits(GPIOC, GPIO_Pin_0);    /* LED2 ligado  */
        Delay_Ms(250);
    }
}
