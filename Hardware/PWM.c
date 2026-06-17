#include "stm32f10x.h"

/**
  * @brief  PWM初始化
  * @param  无
  * @retval 无
  * @note   使用TIM2通道2，输出引脚为PA0
  *         PWM频率 = 72MHz / 72 / 20000 = 50Hz
  *         PWM周期 = 20ms，适合舵机控制
  */
void PWM_Init(void)
{
	/* 开启时钟 */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);   // 开启TIM2时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);   // 开启GPIOA时钟

    /*
    重映射配置（如需使用PA15输出PWM，取消以下注释）
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);    // 开启AFIO时钟
    GPIO_PinRemapConfig(GPIO_PartialRemap_TIM2, ENABLE);    // TIM2部分重映射
    GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);// 禁用JTAG，保留SWD
    */
    
    /* GPIO初始化 */
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;               // PA0引脚
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;          // 复用推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;        // 输出速度50MHz
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* 时基单元初始化 */
    TIM_InternalClockConfig(TIM2);                           // 选择内部时钟
   
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;        // 时钟分频：不分频
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;    // 计数模式：向上计数
    TIM_TimeBaseInitStructure.TIM_Period = 20000 - 1;       // ARR自动重装值，决定PWM周期
    TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;        // PSC预分频值，72分频
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;     // 重复计数器，高级定时器才用
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);

    /* 输出比较初始化 */
    TIM_OCInitTypeDef TIM_OCInitStructure;
    TIM_OCStructInit(&TIM_OCInitStructure);                  // 结构体初始化，赋默认值
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;        // 输出比较模式：PWM模式1
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;// 输出极性：高电平有效
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; // 输出使能
    TIM_OCInitStructure.TIM_Pulse = 0;                       // CCR初始值，初始占空比为0
    TIM_OC2Init(TIM2, &TIM_OCInitStructure);                 // 初始化TIM2通道2

    /* 使能定时器 */
    TIM_Cmd(TIM2, ENABLE);
}

/**
  * @brief  设置PWM占空比（CCR值）
  * @param  Compare: 比较值，范围0~20000，对应高电平时间0~20ms
  * @retval 无
  */
void PWM_SetCompare2(uint16_t Compare)
{
    TIM_SetCompare2(TIM2, Compare);   // 设置TIM2通道2的比较值
}   
