#include "main.h"  //系统头文件
#include "led.h" 
#include "beep.h" 
#include "bh1750.h"
#include "i2c_bh1750.h"
#include "dht11.h"
#include <stdbool.h>
#include "esp8266.h"
#include "onenet.h"
#include "adc.h"
#include "rtc.h"
#include "net_time.h"

RCC_ClocksTypeDef   RCC_Clocks;
bool window_flag = false;
bool human_flag = false;
int current_speed_level = 0;
float illumination = 0.0;//光照强度
DHT11_Data_TypeDef DHT11_Data;//温湿度传感器数据
char lcdBuf[100];//lcd 缓存区

int lamp_percent = 0;
char PUB_BUF[256];//上传数据的buf
const char *devSubTopic[] = {"stm32/smart_G2/sub"};//订阅的MQTT主题
const char devPubTopic[] = "stm32/smart_G2/pub";//发布的MQTT主题
u8 ESP8266_INIT_OK = 0;//esp8266初始化完成标志
unsigned char *dataPtr = NULL;
RTC_TimeTypeDef RTC_TimeStruct;//RTC 时间
int timeout = 0;
int last_human_flag = SET;  // 上一次的状态，初始假设没人（SET）
bool is_home_mode = true;    // true=回家模式, false=离家模式


float gas_value = 0.0;//气体浓度
float humi_max = 80.0;// 湿度报警值
float temp_max = 30.0;// 温度报警值
float light_max = 200.0;// 最大灯光报警值
float light_mix = 40.0;// 最小灯光报警值
float gas_max = 100.0;// 气体报警值
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/
void window_control(bool mode);
void Fan_speed_set(bool speed_level);
void ESP8266_init();
void publish_tip();//上传数据函数
void subscribe_tip();
void light_control(int percent);
static void SYSCLKConfig_STOP(void);


int main(void)
{
	/* Enable Clock Security System(CSS): this will generate an NMI exception
     when HSE clock fails *****************************************************/
  RCC_ClockSecuritySystemCmd(ENABLE);
	
 /*!< At this stage the microcontroller clock setting is already configured, 
       this is done through SystemInit() function which is called from startup
       files before to branch to application main.
       To reconfigure the default setting of SystemInit() function, 
       refer to system_stm32f4xx.c file */

  /* SysTick end of count event each 1ms */
	
  SystemCoreClockUpdate();        //  更新  RCC_Clocks 系统时钟变量      
  RCC_GetClocksFreq(&RCC_Clocks); //  获取  RCC_Clocks  系统时钟
  SysTick_Config(RCC_Clocks.HCLK_Frequency / 1000);  // 设置  SysTick  系统时钟中断为1mS
 RCC_ClocksTypeDef clock_status_wakeup,clock_status_config;
	uint8_t clock_source_wakeup,clock_source_config; 
  /* Insert 50 ms delay */
	delay_init();
  delay_ms(50);           // 延时函数--50mS
	
	USART1_init(115200);    // 初始化串口波特率为115200
	TIM4_PWM_Init(200-1,8400-1);//定时器20ms中断
  TIM3_PWM_Init(200-1,8400-1);//定时器20ms中断
	TIM2_PWM_Init(200-1,8400-1);//定时器20ms中断

	LCD_Init();             // 初始化LCD SPI 接口
	
	GBK_Lib_Init();         // 硬件GBK字库初始化--(如果使用不带字库的液晶屏版本，此处可以屏蔽，不做字库初始化）

	LCD_Clear(WHITE);       // 清屏
	KEY_Init();             //初始化与按键连接的硬件接口
	FAN_init();
	BOMA_Init();
	LED_init();
	BEEP_init();
	BH1750_Init();//光照强度初始化
	DHT11_GPIO_Config(); //温湿度初始化
	window_control(false);//默认进来为关的状态
	ESP8266_init();
 TIM5_Init(2000-1,8400-1);//定时器,用来接收主题 
/* Infinite loop */	
  while (1)
  {
		
		int key1_number = readkey(KEY0_GPIO_PIN);
		int key2_number = readkey(KEY1_GPIO_PIN);
		//printf("key1:%d,key2:%d\r\n",key1_number,key2_number);

		illumination = LIght_Intensity();//光照强度获取
		Read_DHT11(&DHT11_Data);// 温湿度获取
		human_flag = GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_7);
		//printf("BH1750:%0.2f lx\r\n",illumination);
		//printf("temp:%d.%d , humi:%d.%d\r\n",DHT11_Data.temp_int,DHT11_Data.temp_deci,DHT11_Data.humi_int,DHT11_Data.humi_deci);
	  if(GPIO_ReadInputDataBit(BOMA2_GPIO_PORT,BOMA2_GPIO_PIN) == SET)// 拨码3 ,进入低功耗 STM32停止模式
		{
			light_control(100);
				/*设置停止模式时，FLASH进入掉电状态*/
			PWR_FlashPowerDownCmd (ENABLE);
			/* 进入停止模式，设置电压调节器为低功耗模式，等待中断唤醒 */
			PWR_EnterSTOPMode(PWR_Regulator_LowPower,PWR_STOPEntry_WFI);	
				//获取刚被唤醒时的时钟状态	
			//时钟源
			clock_source_wakeup = RCC_GetSYSCLKSource ();
			//时钟频率
			RCC_GetClocksFreq(&clock_status_wakeup);
			
			//从停止模式下被唤醒后使用的是HSI时钟，此处重启HSE时钟,使用PLLCLK
			SYSCLKConfig_STOP();
			
			//获取重新配置后的时钟状态	
			//时钟源
			clock_source_config = RCC_GetSYSCLKSource ();
			//时钟频率
			RCC_GetClocksFreq(&clock_status_config);
		
			//因为刚唤醒的时候使用的是HSI时钟，会影响串口波特率，输出不对，所以在重新配置时钟源后才使用串口输出。
			printf("\r\n重新配置后的时钟状态：\r\n");
			printf(" SYSCLK频率:%d,\r\n HCLK频率:%d,\r\n PCLK1频率:%d,\r\n PCLK2频率:%d,\r\n 时钟源:%d (0表示HSI，8表示PLLCLK)\n", 
				clock_status_config.SYSCLK_Frequency, 
				clock_status_config.HCLK_Frequency, 
				clock_status_config.PCLK1_Frequency, 
				clock_status_config.PCLK2_Frequency, 
				clock_source_config);
				
			printf("\r\n刚唤醒的时钟状态：\r\n");	
			printf(" SYSCLK频率:%d,\r\n HCLK频率:%d,\r\n PCLK1频率:%d,\r\n PCLK2频率:%d,\r\n 时钟源:%d (0表示HSI，8表示PLLCLK)\n", 
				clock_status_wakeup.SYSCLK_Frequency, 
				clock_status_wakeup.HCLK_Frequency, 
				clock_status_wakeup.PCLK1_Frequency, 
				clock_status_wakeup.PCLK2_Frequency, 
				clock_source_wakeup);
				light_control(0);
			
		}
		if(GPIO_ReadInputDataBit(BOMA0_GPIO_PORT,BOMA0_GPIO_PIN) == SET)// 拨码1 ,进入自动模式
		{
			delay_ms(5);
			if(GPIO_ReadInputDataBit(BOMA0_GPIO_PORT,BOMA0_GPIO_PIN) == SET)// 拨码1 on
			{
				if (human_flag == RESET) //回家
				{
						window_control(true);   // 打开窗帘
						if(illumination > light_max)// 白天 关灯
						{
							light_control(0);
						}
						else if(illumination < light_mix)// 晚上 开灯
						{
							light_control(100);
						}
				} 
				else //离家模式
				{
							window_control(false);  // 关闭窗帘
							light_control(0);       // 关闭灯
				}

	 
				//printf("BOMA1 ON\r\n");

				if(DHT11_Data.temp_int > temp_max ||DHT11_Data.humi_int > humi_max)//温度湿度超过阈值打开风扇
				{
					BEEP_ON;
					delay_ms(200);
					BEEP_OFF;
					delay_ms(200);
					Fan_speed_set(1);
					
				}
				else
				{
					Fan_speed_set(0);// 关闭风扇
				}
				
			}
		}
		else //手动控制模式
		{
				if(GPIO_ReadInputDataBit(BOMA1_GPIO_PORT,BOMA1_GPIO_PIN) == SET)// 拨码2 电机的速度
				{
					delay_ms(5);
					if(GPIO_ReadInputDataBit(BOMA1_GPIO_PORT,BOMA1_GPIO_PIN) == SET)// 拨码2 
					{
						//printf("BOMA2 ON\r\n");
						if(key1_number == 1)
						{
								Fan_speed_set(true);
						}
						else if(key1_number == 0)
						{
							Fan_speed_set(false);
						}

					}
				}
				else
				{
					if(key1_number == 1)
					{
						window_control(true);
					}
					else if(key1_number == 0)
					{
						window_control(false);
					}
					if(key2_number == 1)// LED ON
					{
						light_control(100);
					}
					else if(key2_number == 0)//LED OFF
					{
						light_control(0);
					}
				}
					
		}
		
    sprintf(lcdBuf,"智能家居");
		Draw_Font16B(32,10,BLACK,lcdBuf);
		sprintf(lcdBuf,"温度:   %d.%d",DHT11_Data.temp_int,DHT11_Data.temp_deci);
		Draw_Font16B(0,30,BLACK,lcdBuf);
		sprintf(lcdBuf,"湿度:   %d.%d",DHT11_Data.humi_int,DHT11_Data.humi_deci);
		Draw_Font16B(0,50,BLACK,lcdBuf);
		sprintf(lcdBuf,"光照强度:%0.1f  ",illumination);
		Draw_Font16B(0,70,BLACK,lcdBuf);
		sprintf(lcdBuf,"风扇状态:  ");
		Draw_Font16B(0,90,BLACK,lcdBuf);
		if(current_speed_level == true)
		{
				sprintf(lcdBuf,"开");
				Draw_Font16B(90,90,GREEN,lcdBuf);
		}
		else
		{
				sprintf(lcdBuf,"关");
				Draw_Font16B(90,90,RED,lcdBuf);
		}
			sprintf(lcdBuf,"人体状态:");
		Draw_Font16B(0,110,BLACK,lcdBuf);
		if(human_flag == RESET)
		{
				sprintf(lcdBuf,"有人");
				Draw_Font16B(80,110,RED,lcdBuf);
		}
		else
		{
				sprintf(lcdBuf,"无人");
				Draw_Font16B(80,110,GREEN,lcdBuf);
		}
		if(timeout > 5)// 3s 
		{
			publish_tip();//发布
			timeout = 0;
		}
		
		blinkLED();
		delay_ms(300);  
	  timeout ++;
	}
}

void TIM5_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM5,TIM_IT_Update)==SET) //溢出中断
	{                                    
			/*解析接收的mqtt信息*/
		subscribe_tip();//订阅
	}
	TIM_ClearITPendingBit(TIM5,TIM_IT_Update);  //清除中断标志位
}

void TIM4_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM4, TIM_IT_Update) != RESET) // 检查TIM4更新中断标志位
    {
        // 清除TIM4更新中断标志位
        TIM_ClearITPendingBit(TIM4, TIM_IT_Update);
//        printf("TIM4 OUT\r\n");
        // 在这里添加中断处理代码
    }
}

void window_control(bool mode) // 0关、1开
{
	if(mode == 1)//开
	{
		TIM_SetCompare4(TIM4,15);
		window_flag = true;
	}
	if(mode == 0)
	{
		TIM_SetCompare4(TIM4,5);
		window_flag = false;
	}
}
void Fan_speed_set(bool speed_level)// 1 on 0 off
{
	if(speed_level == true)
	{
		GPIO_SetBits(FAN_GPIO_PORT,FAN_GPIO_PIN);
		current_speed_level = 1;
	
	}
	else
	{
		GPIO_ResetBits(FAN_GPIO_PORT,FAN_GPIO_PIN);
		current_speed_level = 0;
	}
}


void ESP8266_init()
{
	USARTx_Config();//stm32-8266通讯串口
	if(!ESP8266_INIT_OK){
		sprintf(lcdBuf,"Waiting For");
		Draw_Font16B(0,64,RED,lcdBuf);
		sprintf(lcdBuf,"WiFi");
		Draw_Font16B(0,80,RED,lcdBuf);
		sprintf(lcdBuf,"Connection");
		Draw_Font16B(0,96,RED,lcdBuf);
	}
	//ESP8266_Init();					//初始化ESP8266
	ESP8266_Init();
	LCD_Clear(WHITE);       // 清屏
	
	sprintf(lcdBuf,"Waiting For");
	Draw_Font16B(0,64,RED,lcdBuf);
	sprintf(lcdBuf,"MQTT Server");
	Draw_Font16B(0,80,RED,lcdBuf);
	sprintf(lcdBuf,"Connection");
	Draw_Font16B(0,96,RED,lcdBuf);
	while(OneNet_DevLink()){//接入OneNET
	delay_ms(500);
	}	
	BEEP_ON;//鸣叫提示接入成功
	delay_ms(250);
	BEEP_OFF;
	OneNet_Subscribe(devSubTopic, 1);//订阅mqtt主题
	LCD_Clear(WHITE);       // 清屏
}
void publish_tip() // 上传数据函数
{
    float temp = DHT11_Data.temp_int + (DHT11_Data.temp_deci / 10.0); // 温度 21 8 = 21+0.8= 21.8
    float humi = DHT11_Data.humi_int + (DHT11_Data.humi_deci / 10.0); // 湿度
    int Beep_status = GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_5);

    DEBUG_LOG("发布数据 ----- Publish");



    // 将时间字段添加到 JSON 数据中
    sprintf(PUB_BUF, "{\"temp\":%0.1f,\"humi\":%0.1f,\"light\":%0.1f,\"beep\":%d,\"lamp\":%d,\"fan\":%d,\"window\":%d,\"human\":%d}",
            temp, humi, illumination, Beep_status, lamp_percent, current_speed_level, window_flag, human_flag);

    OneNet_Publish(devPubTopic, PUB_BUF);
    ESP8266_Clear();
}
void subscribe_tip()//订阅数据函数 
{
		/*解析接收的mqtt信息*/
		dataPtr = ESP8266_GetIPD(1);
		if(dataPtr != NULL)
		{
		 OneNet_RevPro(dataPtr);
		}
}

void light_control(int percent) // 0~100%
{
	lamp_percent = percent;
	int temp_percent =abs(percent-100)*2;//需要在C99模式
	TIM_SetCompare2(TIM2, temp_percent);
}
/**
  * @brief  停机唤醒后配置系统时钟: 使能 HSE, PLL
  *         并且选择PLL作为系统时钟.
  * @param  None
  * @retval None
  */
static void SYSCLKConfig_STOP(void)
{
  /* After wake-up from STOP reconfigure the system clock */
  /* 使能 HSE */
  RCC_HSEConfig(RCC_HSE_ON);
  
  /* 等待 HSE 准备就绪 */
  while (RCC_GetFlagStatus(RCC_FLAG_HSERDY) == RESET)
  {
  }
  
  /* 使能 PLL */ 
  RCC_PLLCmd(ENABLE);
  
  /* 等待 PLL 准备就绪 */
  while (RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET)
  {
  }
  
  /* 选择PLL作为系统时钟源 */
  RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);
  
  /* 等待PLL被选择为系统时钟源 */
  while (RCC_GetSYSCLKSource() != 0x08)
  {
  }
}

#ifdef  USE_FULL_ASSERT

/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t* file, uint32_t line)
{ 
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */

  /* Infinite loop */
  while (1)
  {
  }
}
#endif





/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/



	
/********************************************************************************

//代码功能：  标准库实例例程

//STM32F4工程模板-库函数版本
//DevEBox  大越创新
//淘宝店铺：mcudev.taobao.com
//淘宝店铺：shop389957290.taobao.com	

*******************************************************************************/	



