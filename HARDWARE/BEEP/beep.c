#include "beep.h"

/**
 * @brief  初始化蜂鸣器GPIO引脚（PB13）
 * @param  无
 * @retval 无
 */
void Beep_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 1. 开启GPIOB的时钟
    RCC_APB2PeriphClockCmd(BEEP_GPIO_CLK, ENABLE);

    // 2. 配置PB13为推挽输出模式
    GPIO_InitStructure.GPIO_Pin = BEEP_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;      // 推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;     // 速度50MHz
    GPIO_Init(BEEP_GPIO_PORT, &GPIO_InitStructure);

    // 3. 默认输出低电平，使蜂鸣器保持静音状态
    BEEP_OFF();
}
