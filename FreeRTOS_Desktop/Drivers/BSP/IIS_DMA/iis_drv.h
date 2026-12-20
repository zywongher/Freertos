#ifndef _IIS_DRV_H
#define _IIS_DRV_H

#include "stm32f4xx.h"
#include "./SYSTEM/usart/usart.h"
extern I2S_HandleTypeDef g_i2s2_handle;

#define IIS_SDIN_GPIO_PIN  GPIO_PIN_3        /*iis输入引脚*/
#define IIS_SDIN_GPIO      GPIOC
#define IIS_SDIN_RCC_CLK_ENABLE()           do{__HAL_RCC_GPIOC_CLK_ENABLE();}while(0)

#define IIS_SDOUT_GPIO_PIN  GPIO_PIN_2       /*iis输出引脚*/
#define IIS_SDOUT_GPIO      GPIOC
#define IIS_SDOUT_RCC_CLK_ENABLE()          do{__HAL_RCC_GPIOC_CLK_ENABLE();}while(0)

#define IIS_MCLK_GPIO_PIN  GPIO_PIN_6        /*iis主时钟输出引脚*/
#define IIS_MCLK_GPIO      GPIOC
#define IIS_MCLK_RCC_CLK_ENABLE()           do{__HAL_RCC_GPIOC_CLK_ENABLE();}while(0)

#define IIS_SCLK_GPIO_PIN  GPIO_PIN_13        /*iis时钟引脚*/
#define IIS_SCLK_GPIO      GPIOB
#define IIS_SCLK_RCC_CLK_ENABLE()           do{__HAL_RCC_GPIOB_CLK_ENABLE();}while(0)

#define IIS_LRCK_GPIO_PIN  GPIO_PIN_12        /*iis左右声道时钟引脚*/ 
#define IIS_LRCK_GPIO      GPIOB
#define IIS_LRCK_RCC_CLK_ENABLE()           do{__HAL_RCC_GPIOB_CLK_ENABLE();}while(0)


#define IIS2                                   SPI2
#define IIS2_RCC_CLK_ENABLE()               do{__HAL_RCC_SPI2_CLK_ENABLE();}while(0)


HAL_StatusTypeDef iis2_init(uint32_t i2s_standard,
                            uint32_t i2s_mode, 
                            uint32_t i2s_clock_polarity,
                            uint32_t i2s_dataformat);   /*iis2初始化函数*/

HAL_StatusTypeDef iis2_clksource_setting(uint32_t pllN ,uint32_t pllR); /*iis2锁相环时钟源设置函数，此函数需先于HAL_I2S_Init(&g_i2s2_handle)函数调用*/

HAL_StatusTypeDef iis2_clkcreater_setting(uint16_t iis_DIV ,uint16_t  iis_ODD) ;   /*iis2时钟发生器设置函数*/

uint8_t i2s_samplerate_set(uint32_t samplerate);

#endif





