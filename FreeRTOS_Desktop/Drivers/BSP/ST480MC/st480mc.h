#ifndef __ST480MC_H
#define __ST480MC_H

#include "stm32f4xx.h"
#include "stm32f407xx.h"
#include "./BSP/IIC/iic.h"
#include "./SYSTEM/usart/usart.h"
#include "math.h"








void my_st480mc_init(void);
void st480mc_set_single_mode(void);
void st480mc_read_xyz(uint8_t * recept_buf);
uint16_t st480mc_get_angle(uint8_t *buf);




#endif










