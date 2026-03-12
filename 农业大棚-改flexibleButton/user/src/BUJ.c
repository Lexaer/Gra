#include "BUJ.h"
u8 dir;//电机转动方向
u8 dis;//电机转动距离
void TIM2_Int_Init(u16 arr,u16 psc)
{
   	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE); //时钟使能

	TIM_TimeBaseStructure.TIM_Period = arr; //设置在下一个更新事件装入活动的自动重装载寄存器周期的值	 计数到5000为500ms
	TIM_TimeBaseStructure.TIM_Prescaler =psc; //设置用来作为TIMx时钟频率除数的预分频值  10Khz的计数频率  
	TIM_TimeBaseStructure.TIM_ClockDivision = 0; //设置时钟分割:TDTS = Tck_tim
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  //TIM向上计数模式
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure); //根据TIM_TimeBaseInitStruct中指定的参数初始化TIMx的时间基数单位
 
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE ); //使能指定的TIM3中断,允许更新中断

	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;  //TIM3中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;  //先占优先级0级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;  //从优先级3级
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
	NVIC_Init(&NVIC_InitStructure);  //根据NVIC_InitStruct中指定的参数初始化外设NVIC寄存器

	TIM_Cmd(TIM2, ENABLE);  //使能TIMx外设				 
}


//定时器1MS
//TIM2_Int_Init(19,7199);//2MS系统定时
   
//步进电机IO初始化
void BUJ_Init(void)
{
 GPIO_InitTypeDef  GPIO_InitStructure;
 	
 RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB|RCC_APB2Periph_GPIOC, ENABLE);	 
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);//打开AFIO时钟
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);//完全关闭JTAG-DP  开启SW-DP
 GPIO_InitStructure.GPIO_Pin   =  BUJ1_GPIOPin;				
 GPIO_InitStructure.GPIO_Mode  =  GPIO_Mode_Out_PP; 		 
 GPIO_InitStructure.GPIO_Speed =  GPIO_Speed_50MHz;		
 GPIO_Init(BUJ1_GPIOX, &GPIO_InitStructure);
	
 GPIO_InitStructure.GPIO_Pin   =  BUJ2_GPIOPin;				
 GPIO_InitStructure.GPIO_Mode  =  GPIO_Mode_Out_PP; 		 
 GPIO_InitStructure.GPIO_Speed =  GPIO_Speed_50MHz;		
 GPIO_Init(BUJ2_GPIOX, &GPIO_InitStructure);

 GPIO_InitStructure.GPIO_Pin   =  BUJ3_GPIOPin;				
 GPIO_InitStructure.GPIO_Mode  =  GPIO_Mode_Out_PP; 		 
 GPIO_InitStructure.GPIO_Speed =  GPIO_Speed_50MHz;		
 GPIO_Init(BUJ3_GPIOX, &GPIO_InitStructure);	

 GPIO_InitStructure.GPIO_Pin   =  BUJ4_GPIOPin;				
 GPIO_InitStructure.GPIO_Mode  =  GPIO_Mode_Out_PP; 		 
 GPIO_InitStructure.GPIO_Speed =  GPIO_Speed_50MHz;		
 GPIO_Init(BUJ4_GPIOX, &GPIO_InitStructure);	

 TIM2_Int_Init(19,7199);//2MS系统定时
}


/***********************
函数名：Stepmotor_BeatSwitch
函数功能：节拍切换函数
形参：u8 dir 电机转向      LEFT    RIGHT
返回值：void
函数说明：
************************/

void Stepmotor_BeatSwitch(u8 dir)
{
	static u8 cnt=0;
	if(dir == LEFT)
	{
		switch(++cnt)
		{
			case 1:BEAT1;break;
			case 2:BEAT2;break;
			case 3:BEAT3;break;
			case 4:BEAT4;break;	
		}
	}
	if(dir == RIGHT)
	{
		switch(++cnt)
		{
			case 1:BEAT4;break;
			case 2:BEAT3;break;
			case 3:BEAT2;break;
			case 4:BEAT1;break;	
		}
	}
	cnt %=4;
}

/***********************
函数名：Stepmotor_Stop
函数功能：步进电机停转
形参：void
返回值：void
函数说明：
************************/


void Stepmotor_Stop(void)
{
	BUJ1=0; BUJ2=0; BUJ3=0;BUJ4=0;
}

/***********************
函数名：Stepmotor_Control
函数功能：步进电机控制函数
形参：s8 distance
返回值：void
函数说明：
1、distance = 0   电机停转   TIM4关闭
2、distance > 0   电机左转   TIM4开启
3、distance < 0   电机右转   TIM4开启
u8 dir;//电机转动方向
u8 dis;//电机转动距离
************************/
void Stepmotor_Control(s8 distance)
{
	if(distance == 0)
	{
		TIM_Cmd(TIM2, DISABLE);//失能定时器
		Stepmotor_Stop();//停止转动
	}
	else if(distance>0)
	{
		TIM_Cmd(TIM2, ENABLE);//使能定时器
		dir=LEFT;//左转
		dis=distance;
	}
	else if(distance<0)
	{
		TIM_Cmd(TIM2, ENABLE);//使能定时器
		dir=RIGHT;//右转转
		dis=-distance;
	}

}

/*中断标志必须清除，否则程序卡死*/
//2ms更新一次
//定时器2中断服务程序
void TIM2_IRQHandler(void)   //TIM3中断
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET) //检查指定的TIM中断发生与否:TIM 中断源 
	{
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update  );  //清除TIMx的中断待处理位:TIM 中断源
		static u16 num=0;//记录更新次数
		Stepmotor_BeatSwitch(dir);
		num++;
		//计算行程
		if(num >= dis*32)
		{
			num=0;
			TIM_Cmd(TIM2, DISABLE);//失能定时器
			Stepmotor_Stop();//停止转动
		}
	
	}
}

