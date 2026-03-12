#ifndef __BUJ_H
#define __BUJ_H	 
#include "includes.h"

#define BUJ1_GPIOX    GPIOA
#define BUJ1_GPIOPin  GPIO_Pin_12  //4

#define BUJ2_GPIOX    GPIOA
#define BUJ2_GPIOPin  GPIO_Pin_15 //3

#define BUJ3_GPIOX    GPIOB
#define BUJ3_GPIOPin  GPIO_Pin_3 //2

#define BUJ4_GPIOX    GPIOB
#define BUJ4_GPIOPin  GPIO_Pin_4 //1

#define BUJ1 PAout(12)
#define BUJ2 PAout(15)	
#define BUJ3 PBout(3)	
#define BUJ4 PBout(4)


//节拍宏定义
#define BEAT1   {BUJ1=1; BUJ2=0; BUJ3=0;BUJ4=0;}
#define BEAT2   {BUJ1=0; BUJ2=1; BUJ3=0;BUJ4=0;}
#define BEAT3   {BUJ1=0; BUJ2=0; BUJ3=1;BUJ4=0;}
#define BEAT4   {BUJ1=0; BUJ2=0; BUJ3=0;BUJ4=1;}

#define LEFT 7 //左转
#define RIGHT 8 //右转

extern u8 dir;//电机转动方向

void BUJ_Init(void);//初始化
void TIM2_Int_Init(u16 arr,u16 psc);
void Stepmotor_Control(s8 distance);
		 				    
#endif
