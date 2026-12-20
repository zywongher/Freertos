#ifndef _PWR_H
#define _PWR_H

#include  "stm32f4xx.h"
#include "./BSP/RTC/rtc.h"
#include "./SYSTEM/usart/usart.h"
#include "./BSP/LCD/lcd.h"
#include "./BSP/LED/led.h"


void my_goto_sleepmode(void);/*进入睡眠模式*/
void my_goto_stopmode(void);/*进入停止模式*/
void my_goto_standbymode(void);/*进入待机模式*/
void my_wakeup_init(void);/*唤醒引脚PA0初始化*/








#endif














