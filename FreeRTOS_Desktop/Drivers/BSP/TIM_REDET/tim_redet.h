#ifndef __TIM_REDET_H
#define __TIM_REDET_H

#include "stm32f4xx.h"
#include "stm32f407xx.h"

extern  uint8_t g_period_num;
extern  uint32_t g_capture_data;
extern  uint8_t g_capture_sta ;/*捕获状态位*/
extern  uint32_t capture_time;/*捕获时间*/
void my_tim_init(uint16_t psc ,uint16_t arr);



#endif


