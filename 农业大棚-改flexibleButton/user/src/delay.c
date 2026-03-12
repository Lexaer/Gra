#include "delay.h"
#include "stm32f10x.h"
/***********************
函数名：delay_us
函数功能：微秒延时
形参：u32 nus
返回值：void
函数说明：
1us -- 72个__NOP();
************************/

void delay_us(u32 nus)
{
//	while(nus--)
//	{
//		
//		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
//		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
//		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
//		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
//		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
//		__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();__NOP();
//	}
	SysTick->LOAD = 72 * nus;				//设置定时器重装值
	SysTick->VAL = 0x00;					//清空当前计数值
	SysTick->CTRL = 0x00000005;				//设置时钟源为HCLK，启动定时器
	while(!(SysTick->CTRL & 0x00010000));	//等待计数到0
	SysTick->CTRL = 0x00000004;				//关闭定时器
}



/***********************
函数名：delay_ms
函数功能：毫秒延时
形参：u32 nms
返回值：void
************************/
void delay_ms(u32 nms)
{
	while(nms--)
	{
		delay_us(1000);
	}
}











