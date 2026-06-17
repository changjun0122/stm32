#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Key.h"		
#include "Servo.h"	

uint8_t KeyNum;      // 按键键值
float Angle;         // 舵机角度



int main(void)
{
	/*模块初始化*/
	OLED_Init();		// OLED初始化
	Key_Init();		// 按键初始化
	Servo_Init();		// 舵机初始化
	
	OLED_ShowString(1, 1, "Angle:");  // 在OLED第1行第1列显示"Angle:"
	
	while (1)
	{
		KeyNum = Key_GetNum();       // 获取按键键值
		if (KeyNum == 1)              // 如果按键1被按下
		{
			Angle += 90;          // 角度增加90度
			if (Angle > 180)      // 如果角度超过180度
			{
				Angle = 0;    // 角度归零
			}
			Servo_SetAngle(Angle);           // 设置舵机角度
			OLED_ShowNum(1, 7, Angle, 3);    // 在OLED第1行第7列显示角度值，3位数字
		}
	}
}
