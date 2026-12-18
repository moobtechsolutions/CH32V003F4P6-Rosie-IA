#include "debug.h"

/*
 * Blink no PD0 - CH32V003F4P6 (placa EVT-R0)
 * Jumper do PD0 para o LED1 no header de LEDs.
 */

int main(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    SystemCoreClockUpdate();
    Delay_Init();

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitStructure);

    while (1)
    {
        GPIO_SetBits(GPIOD, GPIO_Pin_0);
        Delay_Ms(500);
        GPIO_ResetBits(GPIOD, GPIO_Pin_0);
        Delay_Ms(500);
    }
}
