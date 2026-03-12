#include "gizwits_protocol.h"
#include "gizwits_product.h"
#include "main.h"
extern dataPoint_t currentDataPoint;
 void Gizwits_Init(void)
{
	Tim1_Init();//TIM1初始化
	Usart3_Init(9600);//USART3+初始化
	memset((uint8_t*)&currentDataPoint, 0, sizeof(dataPoint_t));
	gizwitsInit();
}
int main(void)
{
	
		
//	SysTick_Config(SystemCoreClock /1000);

	Usart1_Init(115200);//串口1初始化
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//中断组的选择
	Led_Init();//LED补光初始化
//  Key_Init();
	user_button_init();//按键初始化
	OLED_Init();//OLED初始化
	DHT11_Init();//DHT11初始化
	ADC1_Init();//模数转换初始化。土壤、光照强度转换
	Buz_Init();//蜂鸣器初始化
	Water_Init();//水泵初始化
	Fan_Init();//风扇初始化
	Hot_Init();//加热器初始化
	Act24_Init();//数据存储器初始化
//	BUJ_Init();//步进电机初始化
	usart2_init(9600);
	Gizwits_Init();//机智云初始化

while(1)
{
		Smart_Greenhouse();

}







}

