#include "key.h"
#include "flexible_button.h"
#include "includes.h"
#include <string.h>

#define ENUM_TO_STR(e) (#e)


uint8_t KeyValue = 0;


typedef enum
{
    USER_BUTTON_0 = 0,
    USER_BUTTON_1,
	USER_BUTTON_2,
	USER_BUTTON_3,
    USER_BUTTON_MAX
} user_button_t;


static char *enum_event_string[] = {
    ENUM_TO_STR(FLEX_BTN_PRESS_DOWN),
    ENUM_TO_STR(FLEX_BTN_PRESS_CLICK),
    ENUM_TO_STR(FLEX_BTN_PRESS_DOUBLE_CLICK),
    ENUM_TO_STR(FLEX_BTN_PRESS_REPEAT_CLICK),
    ENUM_TO_STR(FLEX_BTN_PRESS_SHORT_START),
    ENUM_TO_STR(FLEX_BTN_PRESS_SHORT_UP),
    ENUM_TO_STR(FLEX_BTN_PRESS_LONG_START),
    ENUM_TO_STR(FLEX_BTN_PRESS_LONG_UP),
    ENUM_TO_STR(FLEX_BTN_PRESS_LONG_HOLD),
    ENUM_TO_STR(FLEX_BTN_PRESS_LONG_HOLD_UP),
    ENUM_TO_STR(FLEX_BTN_PRESS_MAX),
    ENUM_TO_STR(FLEX_BTN_PRESS_NONE),
};

static char *enum_btn_id_string[] = {
    ENUM_TO_STR(USER_BUTTON_0),
    ENUM_TO_STR(USER_BUTTON_1),
    ENUM_TO_STR(USER_BUTTON_MAX),
};

static flex_button_t user_button[USER_BUTTON_MAX];

static uint8_t common_btn_read(void *arg)
{
    uint8_t value = 0;

    flex_button_t *btn = (flex_button_t *)arg;

    switch (btn->id)
    {
    case USER_BUTTON_0:
        value = GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_0);
        break;
    case USER_BUTTON_1:
        value = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_5);
        break;
	case USER_BUTTON_2:
		value = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_8);
		break;
	case USER_BUTTON_3:
		value = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_9);
		break;	
	
    default:
        assert_param(0);
    }

    return value;
}


static void non_combination_btn_event(flex_button_t *btn)
{
	switch (btn->id)
    {
        case USER_BUTTON_0:
        {
            switch (btn->event)
            {
                case FLEX_BTN_PRESS_DOWN:	
					KeyValue = 1;					
                    break;
                case FLEX_BTN_PRESS_CLICK:
					
                    break;
                case FLEX_BTN_PRESS_DOUBLE_CLICK:
                    break; 
                default:
                    break;
            }
            break;
        }

        case USER_BUTTON_1:
        {
            switch (btn->event)
            {
                case FLEX_BTN_PRESS_DOWN:
					KeyValue = 2;
                    break;
                case FLEX_BTN_PRESS_CLICK:
					
                    break;
                case FLEX_BTN_PRESS_DOUBLE_CLICK:
                    break;
                default:
                    break;
            }
            break;
        }
        case USER_BUTTON_2:
        {
            switch (btn->event)
            {
                case FLEX_BTN_PRESS_DOWN:
					KeyValue = 3;
                    break;
                case FLEX_BTN_PRESS_CLICK:
					
                    break;
                case FLEX_BTN_PRESS_DOUBLE_CLICK:
                    break;
                default:
                    break;
            }
            break;
        }
        case USER_BUTTON_3:
        {
            switch (btn->event)
            {
                case FLEX_BTN_PRESS_DOWN:
					KeyValue = 4;
                    break;
                case FLEX_BTN_PRESS_CLICK:
					
                    break;
                case FLEX_BTN_PRESS_DOUBLE_CLICK:
                    break;
                default:
                    break;
            }
            break;
        }
        default:
			KeyValue = 0;
            break;
    }
}
static void common_btn_evt_cb(void *arg)
{
    flex_button_t *btn = (flex_button_t *)arg;

	//非组合按键处理
	non_combination_btn_event(btn);
	
	//组合按键处理
    if ((flex_button_event_read(&user_button[USER_BUTTON_0]) == FLEX_BTN_PRESS_CLICK) &&\
        (flex_button_event_read(&user_button[USER_BUTTON_1]) == FLEX_BTN_PRESS_CLICK))
    {
        
    }
}

static void KEY_Init(void)
{
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);//打开GPIOA时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);//打开GPIOB时钟
	
	GPIO_InitTypeDef GPIO_InitStruct={0};//定义结构体变量名
	
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;//配置为输入模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;//配置管脚
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;//配置为输入模式
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_5|GPIO_Pin_8|GPIO_Pin_9 ;//配置管脚
	GPIO_Init(GPIOB,&GPIO_InitStruct);	
		
}

void user_button_init(void)
{
    int i;
    
	memset(&user_button[0], 0x0, sizeof(user_button));

	KEY_Init();
    for (i = 0; i < USER_BUTTON_MAX; i ++)
    {
        user_button[i].id = i;
        user_button[i].usr_button_read = common_btn_read;
        user_button[i].cb = common_btn_evt_cb;
        user_button[i].pressed_logic_level = 0;
        user_button[i].short_press_start_tick = FLEX_MS_TO_SCAN_CNT(1000);	//短按
        user_button[i].long_press_start_tick = FLEX_MS_TO_SCAN_CNT(1500);	//长按 
        user_button[i].long_hold_start_tick = FLEX_MS_TO_SCAN_CNT(3000);	//长按 保持


        flex_button_register(&user_button[i]);
    }
}



/***********************
函数名：Key_Init
函数功能：按键初始化
形参：void
返回值：void
函数说明：
KEY1  -PAO  KEY2--PB5  KEY3--PB8  KEY4  --PB6  按下为低电平
KEY1 --- PA0 --- 浮空输入模式
KEY2 --- PB5 --- 浮空输入模式
KEY3 --- PB8 --- 浮空输入模式
KEY4 --- PB9 --- 浮空输入模式
软件设计：
1、	打开时钟
2、	初始化IO
3、	按键扫描
************************/

//void Key_Init(void)
//{
//	
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);//打开GPIOA时钟
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);//打开GPIOB时钟
//	
//	GPIO_InitTypeDef GPIO_InitStruct={0};//定义结构体变量名
//	
//	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;//配置为浮空输入模式
//	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;//配置管脚
//	GPIO_Init(GPIOA,&GPIO_InitStruct);
//	
//	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;//配置为浮空输入模式
//	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_5|GPIO_Pin_8|GPIO_Pin_9 ;//配置管脚
//	GPIO_Init(GPIOB,&GPIO_InitStruct);
//}

/***********************
函数名：key_scan
函数功能：按键扫描
形参：void
返回值：u8  返回键值
函数说明：
************************/

//uint8_t key_scan(void)
//{
//	static uint8_t key_flag = 0;
//	
//	if(((!KEY1) || (!KEY2) || (!KEY3)||( !KEY4)) && key_flag == 0)//判断按键是否按下
//	{
//		//按键软件消抖
//		delay_ms(30);
//		if(!KEY1)
//		{
//			key_flag = 1;
//			return 1;
//		}
//		if(!KEY2)
//		{
//			key_flag = 1;
//			return 2;
//		}
//		if(!KEY3)
//		{
//			key_flag = 1;
//			return 3;
//		}
//		if(!KEY4)
//		{
//			key_flag = 1;
//			return 4;
//		}
//	}
//	else if((KEY1 && KEY2 && KEY3 && KEY4) && key_flag == 1)//判断按键是否松手
//	{
//		key_flag = 0;
//	}
//	return 0;
//}

