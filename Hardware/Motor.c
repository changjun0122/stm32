#include "stm32f10x.h"						// STM32F10x系列标准外设库头文件
#include "PWM.h"							// PWM驱动头文件

/**
  * @brief  电机初始化函数，配置电机控制引脚和PWM
  * @param  无
  * @retval 无
  * @note   使用GPIOA的Pin4和Pin5作为电机方向控制引脚，通过PWM控制电机转速
  */
void Motor_Init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);		// 使能GPIOA端口时钟

    GPIO_InitTypeDef GPIO_InitStructure;						// 定义GPIO初始化结构体变量
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5;  	// 选择GPIO引脚：PinA4和PinA5，用于控制电机正反转方向
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;			// 设置引脚模式为推挽输出，用于控制电机方向（高低电平控制）
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;			// 设置引脚输出速度为50MHz
    GPIO_Init(GPIOA, &GPIO_InitStructure);						// 根据结构体参数初始化GPIOA

    PWM_Init();												// 调用PWM初始化函数，配置定时器输出PWM波形
}

/**
  * @brief  设置电机转速
  * @param  Speed 电机转速值，范围：0~200（对应PWM占空比0%~100%）
  * @retval 无
  * @note   通过改变PWM比较值来调节电机速度，数值越大转速越快
  */
void Motor_SetSpeed(int8_t Speed)
{
    if (Speed >= 0)
    {
        GPIO_SetBits(GPIOA, GPIO_Pin_4);
        GPIO_ResetBits(GPIOA, GPIO_Pin_5);
        PWM_SetCompare3(Speed);
    }
    else
    {
        GPIO_ResetBits(GPIOA, GPIO_Pin_4);
        GPIO_SetBits(GPIOA, GPIO_Pin_5);
        PWM_SetCompare3(-Speed);
    }
}
