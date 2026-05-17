
#include "tim.h"


void TIM4_PWM_Init(u16 arr,u16 psc)//舵机
{
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_OCInitTypeDef TIM_OCInitStructure; // 定义定时器输出比较模式结构体变量
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);  ///使能TIM3时钟
	GPIO_PinAFConfig(GPIOB, GPIO_PinSource9, GPIO_AF_TIM4); // 将PB9引脚配置为TIM4的复用功能
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_25MHz;
	GPIO_Init(GPIOB,&GPIO_InitStructure);
	
  TIM_TimeBaseInitStructure.TIM_Period = arr; 	//自动重装载值
	TIM_TimeBaseInitStructure.TIM_Prescaler=psc;  //定时器分频
	TIM_TimeBaseInitStructure.TIM_CounterMode=TIM_CounterMode_Up; //向上计数模式
	TIM_TimeBaseInitStructure.TIM_ClockDivision=TIM_CKD_DIV1; 
	TIM_TimeBaseInit(TIM4,&TIM_TimeBaseInitStructure);//初始化TIM3
	
	NVIC_InitStructure.NVIC_IRQChannel=TIM4_IRQn; //定时器4中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0x01; //抢占优先级1
	NVIC_InitStructure.NVIC_IRQChannelSubPriority=0x03; //子优先级3
	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1; // 设置定时器输出比较模式为PWM模式1
  TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High; // 设置输出极性为高电平有效
  TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; // 使能输出状态
  TIM_OC4Init(TIM4, &TIM_OCInitStructure); // 初始化TIM4的输出比较通道4
	
	TIM_OC4PreloadConfig(TIM4, TIM_OCPreload_Enable); // 使能TIM4的输出比较通道4预装载
  TIM_ARRPreloadConfig(TIM4, ENABLE); // 使能TIM4的ARR寄存器预装载
		
	TIM_ITConfig(TIM4,TIM_IT_Update,ENABLE); //允许定时器4更新中断
	TIM_Cmd(TIM4,ENABLE); //使能定时器4
}

void TIM3_PWM_Init(u16 arr, u16 psc) // 初始化TIM3定时器为PWM模式，用于风扇控制
{
    GPIO_InitTypeDef GPIO_InitStructure; // GPIO初始化结构体
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure; // 定时器基本设置结构体
    TIM_OCInitTypeDef TIM_OCInitStructure; // 定时器输出比较模式结构体
    
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE); // 使能TIM3时钟    
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE); // 使能GPIOA时钟    
    
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource6, GPIO_AF_TIM3); // 将PA6引脚配置为TIM3的复用功能
    
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6; // 设置PA6引脚
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF; // 设置复用功能
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; // 设置IO口速度为100MHz
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; // 设置推挽输出
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; // 设置上拉
    GPIO_Init(GPIOA, &GPIO_InitStructure); // 初始化GPIOA
    
    TIM_TimeBaseStructure.TIM_Prescaler = psc; // 设置定时器预分频器
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up; // 设置定时器计数模式为向上计数
    TIM_TimeBaseStructure.TIM_Period = arr; // 设置自动重装载值
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; 
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure); // 初始化TIM3的基本定时器设置
    
    // 初始化TIM3 PWM模式设置
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1; // 选择PWM模式1
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; // 使能比较输出
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High; // 输出极性为高电平有效
    TIM_OC1Init(TIM3, &TIM_OCInitStructure); // 初始化TIM3的输出比较通道1
    TIM_SetCompare1(TIM3, 0); // 设置比较值初始为0
    
    TIM_OC1PreloadConfig(TIM3, TIM_OCPreload_Enable); // 使能TIM3的输出比较通道1的预装载
    TIM_ARRPreloadConfig(TIM3, ENABLE); // 使能TIM3的自动重装载寄存器预装载
    
    TIM_Cmd(TIM3, ENABLE); // 使能TIM3定时器
}

void TIM2_PWM_Init(u32 arr,u32 psc)
{		 					 
	
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	TIM_OCInitTypeDef  TIM_OCInitStructure;
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);  	  //TIM2时钟使能    
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE); 	//使能PB时钟	
	
	GPIO_PinAFConfig(GPIOB,GPIO_PinSource3,GPIO_AF_TIM2); //PB3复用为定时器2
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;           //PB3
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;        //复用功能
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;	//速度100MHz
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;      //推挽复用输出
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;        //上拉
	GPIO_Init(GPIOB,&GPIO_InitStructure);              //初始化PB3
	  
	TIM_TimeBaseStructure.TIM_Prescaler=psc;  //定时器分频
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up; //向上计数模式
	TIM_TimeBaseStructure.TIM_Period=arr;   //自动重装载值
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1; 
	
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseStructure);//初始化定时器2
	
	//初始化TIM2 PWM模式	 
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1; //选择定时器模式:TIM脉冲宽度调制模式1
 	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; //比较输出使能
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;      //输出极性:TIM输出比较极性高
	
	TIM_OC2Init(TIM2, &TIM_OCInitStructure);  

	TIM_OC2PreloadConfig(TIM2, TIM_OCPreload_Enable);  
 
   TIM_ARRPreloadConfig(TIM2,ENABLE);//ARPE使能 
	
	TIM_Cmd(TIM2, ENABLE);  //使能TIM2
 				
}  
void TIM5_Init(u16 arr,u16 psc)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM5,ENABLE);  ///使能TIM5时钟
	
  TIM_TimeBaseInitStructure.TIM_Period = arr; 	//自动重装载值
	TIM_TimeBaseInitStructure.TIM_Prescaler=psc;  //定时器分频
	TIM_TimeBaseInitStructure.TIM_CounterMode=TIM_CounterMode_Up; //向上计数模式
	TIM_TimeBaseInitStructure.TIM_ClockDivision=TIM_CKD_DIV1; 
	
	TIM_TimeBaseInit(TIM5,&TIM_TimeBaseInitStructure);//初始化TIM5
	
	TIM_ITConfig(TIM5,TIM_IT_Update,ENABLE); //允许定时器3更新中断
	TIM_Cmd(TIM5,ENABLE); //使能定时器5
	
	NVIC_InitStructure.NVIC_IRQChannel=TIM5_IRQn; //定时器3中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0x01; //抢占优先级1
	NVIC_InitStructure.NVIC_IRQChannelSubPriority=0x03; //子优先级3
	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	
}

	







