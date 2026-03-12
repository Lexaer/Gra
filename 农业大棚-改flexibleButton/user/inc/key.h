#ifndef _KEY_H
#define _KEY_H


//#include "includes.h"
#include "stdint.h"

#define KEY4 PBin(9)
#define KEY2 PBin(5)
#define KEY3 PBin(8)
#define KEY1 PAin(0)

extern uint8_t KeyValue;
void user_button_init(void);
//void Key_Init(void);
//uint8_t key_scan(void);





#endif

