#ifndef __RTC_H
#define __RTC_H

#include "stm32f4xx.h"
#include "stm32f4xx_hal_rtc.h"
#include "./SYSTEM/delay/delay.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/sys/sys.h"
#include "./BSP/LED/led.h"

extern RTC_HandleTypeDef g_my_rtc_handle;
uint8_t my_rtc_init(void);
HAL_StatusTypeDef my_rtc_settime(uint8_t hours , uint8_t minutes ,uint8_t seconds ,uint8_t format);
HAL_StatusTypeDef my_rtc_setdate(uint8_t years,uint8_t months,uint8_t weeks,uint8_t days);
void my_rtc_gettime(uint8_t *hour, uint8_t *min, uint8_t *sec, uint8_t *ampm);
void my_rtc_getdate(uint8_t *year, uint8_t *month, uint8_t *date, uint8_t *week);
void setclr(uint8_t set_clr);
void rtc_set_wakeup(uint8_t wksel, uint16_t cnt);                                       /* 设置周期性唤醒 */
uint8_t rtc_get_week(uint16_t year, uint8_t month, uint8_t day);                        /* 获取星期 */
void rtc_set_alarma(uint8_t week, uint8_t hour, uint8_t min, uint8_t sec);              /* 设置闹钟 */


#endif














