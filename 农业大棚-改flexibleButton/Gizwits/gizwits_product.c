/**
************************************************************
* @file         gizwits_product.c
* @brief        Gizwits control protocol processing, and platform-related hardware initialization 
* @author       Gizwits
* @date         2017-07-19
* @version      V03030000
* @copyright    Gizwits
*
* @note         Gizwits is only for smart hardware
*               Gizwits Smart Cloud for Smart Products
*               Links | Value Added | Open | Neutral | Safety | Own | Free | Ecology
*               www.gizwits.com
*
***********************************************************/
#include <stdio.h>
#include <string.h>
#include "gizwits_product.h"
#include "includes.h"
u8 flag_WIFI;
u8 Temp=0;//放置温度
u8 Hum=0;//放置湿度
u8 Light=0;//放置光照强度
u8 CO2=0;//放置二氧化碳浓度
u8 Soil=0;//放置土壤湿度
u8 FLAG,FLAG2;
static uint32_t timerMsCount;

/** Current datapoint */
dataPoint_t currentDataPoint;

/**@} */
/**@name Gizwits User Interface
* @{
*/

/**
* @brief Event handling interface

* Description:

* 1. Users can customize the changes in WiFi module status

* 2. Users can add data points in the function of event processing logic, such as calling the relevant hardware peripherals operating interface

* @param [in] info: event queue
* @param [in] data: protocol data
* @param [in] len: protocol data length
* @return NULL
* @ref gizwits_protocol.h
*/
int8_t gizwitsEventProcess(eventInfo_t *info, uint8_t *gizdata, uint32_t len)
{
    uint8_t i = 0;
    dataPoint_t *dataPointPtr = (dataPoint_t *)gizdata;
    moduleStatusInfo_t *wifiData = (moduleStatusInfo_t *)gizdata;
    protocolTime_t *ptime = (protocolTime_t *)gizdata;
    
#if MODULE_TYPE
    gprsInfo_t *gprsInfoData = (gprsInfo_t *)gizdata;
#else
    moduleInfo_t *ptModuleInfo = (moduleInfo_t *)gizdata;
#endif

    if((NULL == info) || (NULL == gizdata))
    {
        return -1;
    }

    for(i=0; i<info->num; i++)
    {
        switch(info->event[i])
        {
        case EVENT_All_control:
            currentDataPoint.valueAll_control = dataPointPtr->valueAll_control;
            GIZWITS_LOG("Evt: EVENT_All_control %d \n", currentDataPoint.valueAll_control);
            if(0x01 == currentDataPoint.valueAll_control)
            {
                       							FLAG=1;
							Water_ON;
							Fan_ON;
							Hot_ON;
						  TIM_SetCompare3(TIM3,0);//关闭led
							Stepmotor_Control(64);//user handle
            }
            else
            {
                 			FLAG=0;
							Water_OFF;//user handle
							Fan_OFF;
							Hot_OFF;
							TIM_SetCompare3(TIM3,1000);//关闭led
							Stepmotor_Control(-64);			//user handle    
            }
            break;
        case EVENT_Voice:
            currentDataPoint.valueVoice = dataPointPtr->valueVoice;
            GIZWITS_LOG("Evt: EVENT_Voice %d \n", currentDataPoint.valueVoice);
            if(0x01 == currentDataPoint.valueVoice)
            {
           	Buz_ON;//user handle
            }
            else
            {
             Buz_OFF;//user handle    
            }
            break;
        case EVENT_Water:
            currentDataPoint.valueWater = dataPointPtr->valueWater;
            GIZWITS_LOG("Evt: EVENT_Water %d \n", currentDataPoint.valueWater);
            if(0x01 == currentDataPoint.valueWater)
            {
           Water_ON;//user handle
            }
            else
            {
         Water_OFF;//user handle     
            }
            break;
        case EVENT_Fan:
            currentDataPoint.valueFan = dataPointPtr->valueFan;
            GIZWITS_LOG("Evt: EVENT_Fan %d \n", currentDataPoint.valueFan);
            if(0x01 == currentDataPoint.valueFan)
            {
           	Fan_ON;//user handle
            }
            else
            {
        	Fan_OFF;//user handle   
            }
            break;
        case EVENT_hot:
            currentDataPoint.valuehot = dataPointPtr->valuehot;
            GIZWITS_LOG("Evt: EVENT_hot %d \n", currentDataPoint.valuehot);
            if(0x01 == currentDataPoint.valuehot)
        {
           	Hot_ON;//user handle
            }
            else
            {
            	Hot_OFF;//user handle   
            }
            break;
        case EVENT_sunshade:
            currentDataPoint.valuesunshade = dataPointPtr->valuesunshade;
            GIZWITS_LOG("Evt: EVENT_sunshade %d \n", currentDataPoint.valuesunshade);
            if(0x01 == currentDataPoint.valuesunshade)
         {
           Stepmotor_Control(64);//user handle
            }
            else
            {
            Stepmotor_Control(-64);//user handle      
            }
            break;

        case EVENT_LED:
            currentDataPoint.valueLED = dataPointPtr->valueLED;
            GIZWITS_LOG("Evt: EVENT_LED %d\n", currentDataPoint.valueLED);
            switch(currentDataPoint.valueLED)
            {
            case LED_VALUE0:
                TIM_SetCompare3(TIM3,1000);//关闭led   //user handle
								FLAG2=0;
								Flag=1;
                break;
            case LED_VALUE1:
                TIM_SetCompare3(TIM3,600);//关闭led   //user handle
								Flag=0;
								FLAG2=1;
                break;
            case LED_VALUE2:
                 TIM_SetCompare3(TIM3,300);//关闭led   //user handle
								Flag=0;
								FLAG2=2;
                break;
            case LED_VALUE3:
                TIM_SetCompare3(TIM3,0);//关闭led   //user handle
								Flag=0;
								FLAG2=3;
                break;
            default:
                break;
            }
            break;

        case EVENT_temp:
            currentDataPoint.valuetemp = dataPointPtr->valuetemp;
            GIZWITS_LOG("Evt:EVENT_temp %d\n",currentDataPoint.valuetemp);
      			Temp=currentDataPoint.valuetemp;
						Act24_AutoWrite(&Temp,0,sizeof(Temp),6);
            break;
        case EVENT_humi:
            currentDataPoint.valuehumi = dataPointPtr->valuehumi;
            GIZWITS_LOG("Evt:EVENT_humi %d\n",currentDataPoint.valuehumi);
            	Hum=currentDataPoint.valuehumi;
						Act24_AutoWrite(&Hum,2,sizeof(Hum),6);
            break;
        case EVENT_light:
            currentDataPoint.valuelight = dataPointPtr->valuelight;
            GIZWITS_LOG("Evt:EVENT_light %d\n",currentDataPoint.valuelight);
            	Light=currentDataPoint.valuelight;
						Act24_AutoWrite(&Light,4,sizeof(Light),6);
            break;
        case EVENT_co2:
            currentDataPoint.valueco2 = dataPointPtr->valueco2;
            GIZWITS_LOG("Evt:EVENT_co2 %d\n",currentDataPoint.valueco2);
     		CO2=currentDataPoint.valueco2;
						Act24_AutoWrite(&CO2,6,sizeof(CO2),6);
            break;
        case EVENT_soil:
            currentDataPoint.valuesoil = dataPointPtr->valuesoil;
            GIZWITS_LOG("Evt:EVENT_soil %d\n",currentDataPoint.valuesoil);
           		Soil=currentDataPoint.valuesoil;
						Act24_AutoWrite(&Soil,8,sizeof(Soil),6);
            break;


        case WIFI_SOFTAP:
            break;
        case WIFI_AIRLINK:
            break;
        case WIFI_STATION:
            break;
        case WIFI_CON_ROUTER:
 
            break;
        case WIFI_DISCON_ROUTER:
 
            break;
        case WIFI_CON_M2M:
 	flag_WIFI=1;//Wifi连接成功标志位
            break;
        case WIFI_DISCON_M2M:
							flag_WIFI=0;//wifi连接失败标志位
            break;
        case WIFI_RSSI:
            GIZWITS_LOG("RSSI %d\n", wifiData->rssi);
            break;
        case TRANSPARENT_DATA:
            GIZWITS_LOG("TRANSPARENT_DATA \n");
            //user handle , Fetch data from [data] , size is [len]
            break;
        case WIFI_NTP:
            GIZWITS_LOG("WIFI_NTP : [%d-%d-%d %02d:%02d:%02d][%d] \n",ptime->year,ptime->month,ptime->day,ptime->hour,ptime->minute,ptime->second,ptime->ntp);
            break;
        case MODULE_INFO:
            GIZWITS_LOG("MODULE INFO ...\n");
#if MODULE_TYPE
            GIZWITS_LOG("GPRS MODULE ...\n");
            //Format By gprsInfo_t
            GIZWITS_LOG("moduleType : [%d] \n",gprsInfoData->Type);
#else
            GIZWITS_LOG("WIF MODULE ...\n");
            //Format By moduleInfo_t
            GIZWITS_LOG("moduleType : [%d] \n",ptModuleInfo->moduleType);
#endif
        break;
        default:
            break;
        }
    }

    return 0;
}

/**
* User data acquisition

* Here users need to achieve in addition to data points other than the collection of data collection, can be self-defined acquisition frequency and design data filtering algorithm

* @param none
* @return none
*/
void userHandle(void)
{
 /*
    currentDataPoint.valueTemp = ;//Add Sensor Data Collection
    currentDataPoint.valueHumi = ;//Add Sensor Data Collection
    currentDataPoint.valueCO2 = ;//Add Sensor Data Collection
    currentDataPoint.valueLight = ;//Add Sensor Data Collection
    currentDataPoint.valueSoil = ;//Add Sensor Data Collection

    */
    
}

/**
* Data point initialization function

* In the function to complete the initial user-related data
* @param none
* @return none
* @note The developer can add a data point state initialization value within this function
*/
void userInit(void)
{
    memset((uint8_t*)&currentDataPoint, 0, sizeof(dataPoint_t));
    
    /** Warning !!! DataPoint Variables Init , Must Within The Data Range **/ 
    /*
    currentDataPoint.valueAll_control = ;
    currentDataPoint.valueVoice = ;
    currentDataPoint.valueWater = ;
    currentDataPoint.valueFan = ;
    currentDataPoint.valuehot = ;
    currentDataPoint.valuesunshade = ;
    currentDataPoint.valueLED = ;
    currentDataPoint.valuetemp = ;
    currentDataPoint.valuehumi = ;
    currentDataPoint.valuelight = ;
    currentDataPoint.valueco2 = ;
    currentDataPoint.valuesoil = ;
    currentDataPoint.valueTemp = ;
    currentDataPoint.valueHumi = ;
    currentDataPoint.valueCO2 = ;
    currentDataPoint.valueLight = ;
    currentDataPoint.valueSoil = ;
    */
static	u8 Temp=0;//放置温度
		static	u8 Hum=0;//放置湿度
		static	u8 Light=0;//放置光照强度
		static	u8 CO2=0;//放置二氧化碳浓度
		static	u8 Soil=0;//放置土壤湿度
		Act24_ContinueRead(&Temp,0,sizeof(Temp),6);//读取查重温度阈值
		Act24_ContinueRead(&Hum,2,sizeof(Hum),6);
		Act24_ContinueRead(&Light,4,sizeof(Light),6);
		Act24_ContinueRead(&CO2,6,sizeof(CO2),6);
		Act24_ContinueRead(&Soil,8,sizeof(Soil),6);
				
		currentDataPoint.valueWater =Water;
		currentDataPoint.valueFan =Fan;
    currentDataPoint.valuehot =Hot;
		currentDataPoint.valueVoice =Buz;
		
		currentDataPoint.valuetemp =Temp ;
    currentDataPoint.valuehumi =Hum;
    currentDataPoint.valuelight = Light;
    currentDataPoint.valueco2 =CO2 ;
    currentDataPoint.valuesoil =Soil ;
		
		if(FLAG == 1)
		{
			currentDataPoint.valueAll_control =0x01;
		}else{
			currentDataPoint.valueAll_control =0x00;
		}
		if(dir == LEFT)
		{
			 currentDataPoint.valuesunshade = 0x01;
		}else
		{
			 currentDataPoint.valuesunshade = 0x00;
		}
		
		switch(FLAG2){
			case 0:
				currentDataPoint.valueLED = LED_VALUE0;
				break;
		case 1:
				currentDataPoint.valueLED = LED_VALUE1;
				break;
		case 2:
				currentDataPoint.valueLED = LED_VALUE2;
				break;
		case 3:
				currentDataPoint.valueLED = LED_VALUE3;
				break;
		}
		
		
		
		soil_flag=2;
	light_flag=2;
	DHT11=1;
	Dht11_GetValue();
	Dht11_GetValue();//温湿度
	Get_light_Value();
	Get_soil_Value();
	  currentDataPoint.valueTemp =temp ;//Add Sensor Data Collection
    currentDataPoint.valueHumi = humi;//Add Sensor Data Collection
    currentDataPoint.valueCO2 = CO2_PPM;//Add Sensor Data Collection
    currentDataPoint.valueLight = light_value;//Add Sensor Data Collection
    currentDataPoint.valueSoil =soil_value ;//Add Sensor Data Collection
		soil_flag=1;
	light_flag=1;
	DHT11=0;
}


/**
* @brief  gizTimerMs

* millisecond timer maintenance function ,Millisecond increment , Overflow to zero

* @param none
* @return none
*/
void gizTimerMs(void)
{
    timerMsCount++;
}

/**
* @brief gizGetTimerCount

* Read system time, millisecond timer

* @param none
* @return System time millisecond
*/
uint32_t gizGetTimerCount(void)
{
    return timerMsCount;
}

/**
* @brief mcuRestart

* MCU Reset function

* @param none
* @return none
*/
void mcuRestart(void)
{
__set_FAULTMASK(1);
NVIC_SystemReset();
}
/**@} */

/**
* @brief TIMER_IRQ_FUN

* Timer Interrupt handler function

* @param none
* @return none
*/
void TIMER_IRQ_FUN(void)
{
  gizTimerMs();
}

/**
* @brief UART_IRQ_FUN

* UART Serial interrupt function ，For Module communication

* Used to receive serial port protocol data between WiFi module

* @param none
* @return none
*/
void UART_IRQ_FUN(void)
{
  uint8_t value = 0;
  //value = USART_ReceiveData(USART2);//STM32 test demo
  gizPutData(&value, 1);
}


/**
* @brief uartWrite

* Serial write operation, send data to the WiFi module

* @param buf      : Data address
* @param len       : Data length
*
* @return : Not 0,Serial send success;
*           -1，Input Param Illegal
*/
int32_t uartWrite(uint8_t *buf, uint32_t len)
{
    uint32_t i = 0;
    
    if(NULL == buf)
    {
        return -1;
    }
    
    #ifdef PROTOCOL_DEBUG
    GIZWITS_LOG("MCU2WiFi[%4d:%4d]: ", gizGetTimerCount(), len);
    for(i=0; i<len; i++)
    {
        GIZWITS_LOG("%02x ", buf[i]);
    }
    GIZWITS_LOG("\n");
    #endif

    for(i=0; i<len; i++)
    {
        //USART_SendData(UART, buf[i]);//STM32 test demo
        //Serial port to achieve the function, the buf[i] sent to the module
				USART_SendData(USART3, buf[i]);
			while (USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET);
			if(i >=2 && buf[i] == 0xFF)
			{
				USART_SendData(USART3,0x55);
				while (USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET);
			}
    }


    
    return len;
}


