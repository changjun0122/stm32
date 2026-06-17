#include "stm32f10x.h"
#include "PWM.h"

/**
  * @brief  舵机初始化
  * @param  无
  * @retval 无
  */
void Servo_Init(void)
{
    PWM_Init();  // 初始化PWM输出
}

/**
  * @brief  设置舵机角度
  * @param  Angle: 舵机角度，范围0~180度
  * @retval 无
  * @note   舵机需要0.5ms~2.5ms的高电平脉冲
  *         0度对应0.5ms(500us)，180度对应2.5ms(2500us)
  *         CCR = Angle / 180 * 2000 + 500
  */
void Servo_SetAngle(float Angle)
{
    PWM_SetCompare2(Angle / 180 * 2000 + 500);  // 将角度转换为CCR值
}
