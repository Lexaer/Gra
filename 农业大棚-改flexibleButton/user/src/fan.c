#include "water.h"


/***********************
函数名：Fan_Init
函数功能：风扇初始化
形参：void
返回值：void
函数说明：
水泵 --- PB15 --- 通用推挽输出

软件设计：

************************/

void Fan_Init(void)
{
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);//打开GPIOB时钟
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1,ENABLE);//打开TIM1时钟
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);

	
	GPIO_InitTypeDef GPIO_InitStruct={0};//定义结构体变量名
	
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;//配置推挽输出模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_15;//配置第15号管脚
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;//速度为50Mhz
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
////	//配置TIM1时基单元


	//风扇默认熄灭 --- 低电平
Fan_OFF;
}
//void Fan_Open(u16 speed)
//{
//	
//		TIM_SetCompare3(TIM1,speed);

//}
