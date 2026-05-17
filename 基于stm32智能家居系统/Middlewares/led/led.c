#include "led.h"

void LED_init()
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_AHB1PeriphClockCmd(LED0_GPIO_CLK,ENABLE);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Pin = LED0_GPIO_PIN;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_25MHz;
	
	GPIO_Init(LED0_GPIO_PORT,&GPIO_InitStructure);
	
	GPIO_SetBits(LED0_GPIO_PORT,LED0_GPIO_PIN);
	
}
void FAN_init()
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_AHB1PeriphClockCmd(FAN_GPIO_CLK,ENABLE);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Pin = FAN_GPIO_PIN;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_25MHz;
	
	GPIO_Init(FAN_GPIO_PORT,&GPIO_InitStructure);
	
	//GPIO_SetBits(FAN_GPIO_PORT,FAN_GPIO_PIN);
	GPIO_ResetBits(FAN_GPIO_PORT,FAN_GPIO_PIN);
	
}
void blinkLED()
{
	GPIO_ToggleBits(LED0_GPIO_PORT,LED0_GPIO_PIN);
}
