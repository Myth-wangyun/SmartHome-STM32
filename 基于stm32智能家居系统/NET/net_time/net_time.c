////单片机头文件
//#include "stm32f4xx.h"                  // Device header
//#include "common.h"      
//#include "LCD.h"  

////网络设备驱动
//#include "esp8266.h"

////硬件驱动

//#include "usart.h"
//#include "net_time.h"
////C库
//#include <string.h>
//#include <stdio.h>

////时间端口号
//#define TIME_PORTNUM			"80"
////时间服务器IP
//#define TIME_SERVERIP			"api.k780.com"  

//#define WIFItime_SSID 						"xiaomi"								//	WIFI的名称 必须用2.4G的wifi不能用5G的，且不能用中文、空格
//#define WIFItime_PSWD 						"123456789"				//	WIFI密码

//#define ESP8266time_WIFI_INFO			"AT+CWJAP=\"" WIFItime_SSID "\",\"" WIFItime_PSWD "\"\r\n"
//#define ESP8266time_ONENET_INFO		"AT+CIPSTART=\"TCP\",\"" TIME_SERVERIP "\"," TIME_PORTNUM "\r\n"

//extern unsigned char esp8266_buf[128];
//extern unsigned short esp8266_cnt , esp8266_cntPre ;
//uint8_t aRxBuffer2[1];		// 用来接收串口2发送的数据
//char oledB[100];
//nt_calendar_obj nwt;  //定义结构体变量
//present_time time_now;//当前时间
//extern u8 ESP8266_INIT_OK;
//void ESP8266_ExitUnvarnishSend ( void );

////获取北京时间
////获取北京时间
//void esp8266_time_init()
//{

//	GPIO_InitTypeDef GPIO_Initure;
//	
//	RCC_APB2PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);

//	//ESP8266复位引脚
//	GPIO_Initure.GPIO_Mode = GPIO_Mode_OUT;
//	GPIO_Initure.GPIO_Pin = GPIO_Pin_5;					//GPIOC14-复位
//	GPIO_Initure.GPIO_OType = GPIO_OType_PP;
//	
//	GPIO_Initure.GPIO_PuPd = GPIO_PuPd_DOWN;
//	GPIO_Initure.GPIO_Speed = GPIO_Speed_50MHz;
//	GPIO_Init(GPIOB, &GPIO_Initure);
//	
//	GPIO_WriteBit(GPIOB, GPIO_Pin_5, Bit_RESET);
//	delay_ms(250);
//	GPIO_WriteBit(GPIOB, GPIO_Pin_5, Bit_SET);
//	delay_ms(500);
//	
//	ESP8266_Clear();
//	
//	DEBUG_LOG("0. AT - 测试MCU-8266通讯\r\n");
//	while(ESP8266_SendCmd("AT\r\n","OK"))
//		delay_ms(500);
//	
//	DEBUG_LOG("1. AT+RST - 软复位8266\r\n");
//	ESP8266_SendCmd("AT+RST\r\n", "");
//	delay_ms(500);

//	DEBUG_LOG("2. AT+CWMODE=1,1 - 设置8266工作模式为STA\r\n");
//	while(ESP8266_SendCmd("AT+CWMODE=1\r\n", "OK"))
//		delay_ms(500);

//	
//	DEBUG_LOG("4. AT+CWJAP - 连接WIFI\r\n");
//	while(ESP8266_SendCmd(ESP8266time_WIFI_INFO, "GOT IP"))
//	delay_ms(500);
//	
//	
// DEBUG_LOG("4. AT+CWJAP - 连接WIFI\r\n");
//	while(ESP8266_SendCmd("AT+CIPMUX=0\r\n", "OK"))
//	delay_ms(500);
//	
//	DEBUG_LOG("5. AT+CIPSTART - 连接服务器\r\n");
//	while(ESP8266_SendCmd(ESP8266time_ONENET_INFO, "OK"))
//	delay_ms(500);
//	
//	DEBUG_LOG("6.  ESP8266初始化成功\r\n");
//}

//void get_beijing_time(void)
//{
//  int i;
//  char *cmd;
//  esp8266_time_init();
//	delay_ms(300); 
//  ESP8266_Clear();
//	LCD_Clear(WHITE);//清屏
//	sprintf(oledB,"Waiting For");
//	Draw_Font16B(0,64,RED,oledB);
//	sprintf(oledB,"etwork data");
//	Draw_Font16B(0,80,RED,oledB);
//	sprintf(oledB,"Transfer");
//	Draw_Font16B(0,96,RED,oledB);
//	DEBUG_LOG("7. AT+CIPMODE=1\r\n");
//	while(ESP8266_SendCmd("AT+CIPMODE=1\r\n", "OK")) //传输模式为：透传	
//	delay_ms(500);


//	DEBUG_LOG("8. T+CIPSEND\r\n");
//	while(ESP8266_SendCmd("AT+CIPSEND\r\n", "OK")) //传输模式为：透传	
//  delay_ms(500);
//	
//	DEBUG_LOG("9. GET\r\n");	    
//	cmd="GET http://api.k780.com:88/?app=life.time&appkey=10003&sign=b59bc3ef6191eb9f747dd4e83c99f2a4&format=json&HTTP/1.1\r\n";
//	
//  ESP8266_SendData((unsigned char *)cmd,strlen((const char *)cmd));
//	delay_ms(20);
//	ESP8266_Clear();
//	delay_ms(3000);
//	if(esp8266_cnt != 0)
//   {	
//	
//	char *str_p;
//	char str[20];//2022-06-12 17:55:39

//	str_p = strstr(esp8266_buf,"datetime_1");
//	str_p += 13;
//	sscanf(str_p, "%[^\"]",str);
//	sscanf(str, "%d-%d-%d %d:%d:%d",&nwt.year,&nwt.month,&nwt.day,&nwt.hour,&nwt.min,&nwt.sec);

//		for(i=0;i<20;i++)
//		{
//			printf("%c",str[i]);
//		}
//		printf("\r\n");
//		printf("%d-%d-%d %d:%d:%d\r\n",nwt.year,nwt.month,nwt.day,nwt.hour,nwt.min,nwt.sec);
//	LCD_Clear(WHITE);//清屏
//	sprintf(oledB,"%d-%d-%d %d:%d:%d",nwt.year,nwt.month,nwt.day,nwt.hour,nwt.min,nwt.sec);
//	sprintf(oledB,"Network data");
//	Draw_Font16B(0,64,RED,oledB);
//	sprintf(oledB,"success");
//	Draw_Font16B(0,80,RED,oledB);

//	}

// 
//	while(ESP8266_SendCmd("+++", ""));    /*退出透传模式，发送两次*/
//	DEBUG_LOG("10. \r\n");
//	while(ESP8266_SendCmd("AT+CIPCLOSE\r\n", "OK"))   //关闭连接
//  DEBUG_LOG("11. AT+CIPCLOSE\r\n");

//}

