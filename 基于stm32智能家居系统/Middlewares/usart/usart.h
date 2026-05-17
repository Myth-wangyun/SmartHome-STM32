#ifndef __USART_H
#define __USART_H


#include "stdio.h"	
#include "stm32f4xx_conf.h"


#define USARTx                             USART2

/* 不同的串口挂载的总线不一样，时钟使能函数也不一样，移植时要注意 
 * 串口1和6是      RCC_APB2PeriphClockCmd
 * 串口2/3/4/5/7是 RCC_APB1PeriphClockCmd
 */
#define USARTx_CLK                         RCC_APB1Periph_USART2
#define USARTx_CLOCKCMD                    RCC_APB1PeriphClockCmd
#define USARTx_BAUDRATE                    115200  //串口波特率

#define USARTx_RX_GPIO_PORT                GPIOA
#define USARTx_RX_GPIO_CLK                 RCC_AHB1Periph_GPIOA
#define USARTx_RX_PIN                      GPIO_Pin_3
#define USARTx_RX_AF                       GPIO_AF_USART2
#define USARTx_RX_SOURCE                   GPIO_PinSource3

#define USARTx_TX_GPIO_PORT                GPIOA
#define USARTx_TX_GPIO_CLK                 RCC_AHB1Periph_GPIOA
#define USARTx_TX_PIN                      GPIO_Pin_2
#define USARTx_TX_AF                       GPIO_AF_USART2
#define USARTx_TX_SOURCE                   GPIO_PinSource2

/************************************************************/


#define USART_REC_LEN  			64  	//定义最大接收字节数 64

#define EN_USART1_RX 			  1 		//使能（1）/禁止（0）串口1接收



extern u8 USART_RX_BUF[USART_REC_LEN];     //接收缓冲,最大USART_REC_LEN个字节.

extern u16 RXD1_Num;       //接收数据个数  计数

extern u8  RXD1_STA;          //接收数据状态：0, 接收数据未完成；  大于0，接收数据结束

extern u8 *RXD1_P;           //串口1 接收数据指针

//如果想串口中断接收，请不要注释以下宏定义

void USART1_init(u32 bound);  //初始化串口1

void USART1_DATA_send (unsigned char *DATA_P,unsigned int nCount); //串口1  发送一串数据
void USARTx_Config(void);
void UsartPrintf(char *fmt,...);
void DEBUG_LOG(char *fmt,...);
void Usart2_SendString( unsigned char *str, unsigned short len);

#endif















/********************************************************************************

//代码功能：串口 USART 1 驱动

//STM32F4工程模板-库函数版本
//DevEBox  大越创新
//淘宝店铺：mcudev.taobao.com
//淘宝店铺：shop389957290.taobao.com	

*******************************************************************************/



