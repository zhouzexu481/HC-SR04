#include "stm32f10x.h"
#include "led.h"
#include "usart.h"
#include "delay.h"
#include "oled.h"
#include "ultrasonic.h"
#include "timer.h"
#include "beep.h"

/*****************辰哥单片机设计******************
											STM32
 * 项目			:	HC-SR04超声波传感器实验                     
 * 版本			: V1.0
 * 日期			: 2024.8.27
 * MCU			:	STM32F103C8T6
 * 接口			:	参看ultrasonic.h				
 * IP账号		:	辰哥单片机设计（同BILIBILI|抖音|快手|小红书|CSDN|公众号|视频号等）
 * 作者			:	辰哥 
 * 工作室		: 异方辰电子工作室
 * 讲解视频	:	https://www.bilibili.com/video/BV1nVsteNEXT/?share_source=copy_web
 * 官方网站	:	www.yfcdz.cn

**********************BEGIN***********************/

float distance;

int main(void)
{ 
	
  SystemInit();//配置系统时钟为72M	
	delay_init(72);
	LED_Init();
	LED_On();
	Ultrasonic_Init();
	Beep_Init();
	USART1_Config();//串口初始化
	
	OLED_Init();
	printf("Start \n");
	delay_ms(1000);
	
	OLED_Clear();
	//显示“距离:”
	OLED_ShowChinese(0,0,0,16,1);
	OLED_ShowChinese(16,0,1,16,1);
	OLED_ShowChar(32,0,':',16,1);
	OLED_ShowString(60,20,"cm",16,1);

  while (1)
  {
		LED_Toggle();
		distance = UltrasonicGetLength();
		OLED_ShowNum(40,20,distance,2,16,1);
		
	  // 3. 报警与显示逻辑判断：距离在10cm以内报警并显示文字
        if (distance > 0 && distance <= 10.0f)
        {
           // BEEP_ON();  // 开启蜂鸣器报警
            
            // 在 y=40 位置显示 “警告：距离过近”
            OLED_ShowChinese(0,  40, 2, 16, 1);  // 显示“警” (索引2)
            OLED_ShowChinese(16, 40, 3, 16, 1);  // 显示“告” (索引3)
            OLED_ShowChar(32,    40, ':', 16, 1); // 显示“:”
            OLED_ShowChinese(48, 40, 0, 16, 1);  // 显示“距” (索引0)
            OLED_ShowChinese(64, 40, 1, 16, 1);  // 显示“离” (索引1)
            OLED_ShowChinese(80, 40, 4, 16, 1);  // 显示“过” (索引4)
            OLED_ShowChinese(96, 40, 5, 16, 1);  // 显示“近” (索引5)
        }
        else
        {
            BEEP_OFF(); // 关闭蜂鸣器报警
            
            // 距离恢复正常后，用16个空格清除 y=40 这一行的残留警告文字
            OLED_ShowString(0, 40, "                ", 16, 1); 
        }
        
        delay_ms(50);   // 延时50ms

  }
}





