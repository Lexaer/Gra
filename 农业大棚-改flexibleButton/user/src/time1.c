#include "gizwits_product.h"
#include "time1.h"
#include "flexible_button.h"
/***********************
函数名：
函数功能：定时器1初始化
形参：
返回值：
函数说明：


************************/


void Tim1_Init(void)
{
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1,ENABLE);//打开TIM时钟
	
	//配置TIM1时基单元
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct={0};
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;//向上计数
	TIM_TimeBaseInitStruct.TIM_Period = 1000;//重装载值
	TIM_TimeBaseInitStruct.TIM_Prescaler = 72 - 1;//预分频数
	TIM_TimeBaseInit(TIM1,&TIM_TimeBaseInitStruct);

	TIM_ITConfig(TIM1,TIM_IT_Update, ENABLE);//使能更新中断
	
	//TIM1中优先限配置
	NVIC_InitTypeDef NVIC_InitStruct;
	NVIC_InitStruct.NVIC_IRQChannel=TIM1_UP_IRQn;//配置TIM1中断源
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;//中断使能
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=0;//抢断优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=2;	//子优先级
	NVIC_Init(&NVIC_InitStruct);//初始化配置NVIC（中断向量控制寄存器）
	
	TIM_Cmd(TIM1, ENABLE);//失能定时器


}
uint8_t time1ms = 0;
void TIM1_UP_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM1,TIM_IT_Update) != RESET)
	{
		TIM_ClearITPendingBit(TIM1,TIM_IT_Update);
		gizTimerMs();//协议层需要缓冲时间
			time1ms++;
	
	if(time1ms > 19)
	{
		time1ms = 0;
		flex_button_scan();//按键扫描
	}
	}
}



