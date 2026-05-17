#include "BEEP.h"

void BEEP_init()
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_AHB1PeriphClockCmd(BEEP_GPIO_CLK,ENABLE);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Pin = BEEP_GPIO_PIN;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_25MHz;
	
	GPIO_Init(BEEP_GPIO_PORT,&GPIO_InitStructure);
	
	GPIO_ResetBits(BEEP_GPIO_PORT,BEEP_GPIO_PIN);
	
}

void beep_on()
{
	GPIO_SetBits(BEEP_GPIO_PORT,BEEP_GPIO_PIN);
}