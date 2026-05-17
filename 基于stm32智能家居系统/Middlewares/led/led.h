#ifndef __led_H
#define __led_H	 

#include "stdio.h"	
#include "stm32f4xx_conf.h"



#define LED0_GPIO_PORT  GPIOC			           
#define LED0_GPIO_CLK 	RCC_AHB1Periph_GPIOC		
#define LED0_GPIO_PIN		GPIO_Pin_13		

#define FAN_GPIO_PORT  GPIOA			           
#define FAN_GPIO_CLK 	 RCC_AHB1Periph_GPIOA	
#define FAN_GPIO_PIN	 GPIO_Pin_6	

void LED_init();
void blinkLED();
void FAN_init();

#endif
