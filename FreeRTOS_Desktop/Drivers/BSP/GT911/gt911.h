
/*
 *GT911为LCD1963触控芯片
 *GT911触控芯片的0点为LCD屏幕的右上角，屏幕接线柱的方向为“上”
 *
 *
 */
#ifndef __GT911_H
#define __GT911_H

#include "stm32f4xx.h"
#include "stm32f407xx.h"
#include "./BSP/IIC/iic.h"
#include "./SYSTEM/delay/delay.h"



uint8_t gt911_read_sta(void);
void gt911_read_xy(uint16_t addr ,int16_t * x ,int16_t * y);
void my_gt911_init(void);
void gt911_write_cmd(uint8_t cmd);
void gt911_clear_sta(void);
uint16_t gt911_read_ID(void);

#endif








