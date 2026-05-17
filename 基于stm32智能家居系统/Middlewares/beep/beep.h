#ifndef __beep_H
#define __beep_H	 

#include "stdio.h"	
#include "stm32f4xx_conf.h"



#define BEEP_GPIO_PORT  GPIOA			           
#define BEEP_GPIO_CLK 	RCC_AHB1Periph_GPIOA		
#define BEEP_GPIO_PIN		GPIO_Pin_5		


	/* 定义控制IO的宏 */
#define BEEP_OFF			GPIO_ResetBits(BEEP_GPIO_PORT,BEEP_GPIO_PIN)
#define BEEP_ON				GPIO_SetBits(BEEP_GPIO_PORT,BEEP_GPIO_PIN)
	
	
void BEEP_init();

#endif
