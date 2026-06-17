#ifndef __MOTOR_H__							// 防止头文件重复包含
#define __MOTOR_H__

void Motor_Init(void);						// 电机初始化函数声明
void Motor_SetSpeed(uint8_t Speed);			// 电机速度设置函数声明，参数Speed范围0~200

#endif										// 结束头文件保护
