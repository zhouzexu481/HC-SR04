#ifndef __BEEP_H
#define __BEEP_H

#include "stm32f10x.h"
#include "sys.h"

/*****************蜂鸣器驱动配置******************/
#define BEEP_GPIO_PORT     GPIOB
#define BEEP_GPIO_PIN      GPIO_Pin_13
#define BEEP_GPIO_CLK      RCC_APB2Periph_GPIOB

// 高电平触发 宏定义控制
#define BEEP_ON()          GPIO_SetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN)   // 开启蜂鸣器
#define BEEP_OFF()         GPIO_ResetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN)  // 关闭蜂鸣器

// 位带操作宏定义（可直接赋值 BEEP = 1 或 BEEP = 0）
#define BEEP               PBout(13)

/* 函数声明 */
void Beep_Init(void);

#endif
