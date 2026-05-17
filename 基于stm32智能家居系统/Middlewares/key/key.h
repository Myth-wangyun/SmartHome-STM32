#ifndef __KEY_H
#define __KEY_H	 

#include "stdio.h"	
#include "stm32f4xx_conf.h"


#define KEY0_GPIO_PORT  GPIOB			           
#define KEY0_GPIO_CLK 	RCC_AHB1Periph_GPIOB		
#define KEY0_GPIO_PIN		GPIO_Pin_8		

#define KEY1_GPIO_PORT  GPIOB			           
#define KEY1_GPIO_CLK 	RCC_AHB1Periph_GPIOB		
#define KEY1_GPIO_PIN		GPIO_Pin_7	
#define KEY1_INT_EXTI_PORTSOURCE          EXTI_PortSourceGPIOB
#define KEY1_INT_EXTI_PINSOURCE           EXTI_PinSource7
#define KEY1_INT_EXTI_LINE                EXTI_Line7
#define KEY1_INT_EXTI_IRQ                 EXTI9_5_IRQn

#define KEY1_IRQHandler                   EXTI9_5_IRQHandler

#define BOMA0_GPIO_PORT  GPIOA			           
#define BOMA0_GPIO_CLK 	 RCC_AHB1Periph_GPIOA		
#define BOMA0_GPIO_PIN		GPIO_Pin_12		

#define BOMA1_GPIO_PORT  GPIOA			           
#define BOMA1_GPIO_CLK 	 RCC_AHB1Periph_GPIOA		
#define BOMA1_GPIO_PIN	 GPIO_Pin_15	

#define BOMA2_GPIO_PORT  GPIOA			           
#define BOMA2_GPIO_CLK 	 RCC_AHB1Periph_GPIOA		
#define BOMA2_GPIO_PIN	 GPIO_Pin_1	


void KEY_Init(void);	//IO≥ı ºªØ
int readkey(int buttonpin);
void BOMA_Init();

#endif
