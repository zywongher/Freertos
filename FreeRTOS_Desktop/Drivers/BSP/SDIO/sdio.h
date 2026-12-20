#ifndef _SDIO_H
#define _SDIO_H

#include "stm32f4xx.h"

#define SD_CLOCKDIV         1
#define SD_BUS_WIDE_BIT     SDIO_BUS_WIDE_4B /*SD卡工作时总线宽度为4bit*/

#define SDIO_DATA0_PIN   GPIO_PIN_8
#define SDIO_DATA1_PIN   GPIO_PIN_9
#define SDIO_DATA2_PIN   GPIO_PIN_10
#define SDIO_DATA3_PIN   GPIO_PIN_11
#define SDIO_SCK_PIN     GPIO_PIN_12
#define SDIO_CMD_PIN     GPIO_PIN_2


#define SDIO_DATA0_GPIO  GPIOC
#define SDIO_DATA1_GPIO  GPIOC
#define SDIO_DATA2_GPIO  GPIOC
#define SDIO_DATA3_GPIO  GPIOC
#define SDIO_SCK_GPIO    GPIOC
#define SDIO_CMD_GPIO    GPIOD


#define  SDIO_CLK_ENABLE()               do{__HAL_RCC_SDIO_CLK_ENABLE();}while(0)
#define  SDIO_DATA0_GPIO_CLK_ENABLE()    do{__HAL_RCC_GPIOC_CLK_ENABLE();}while(0)
#define  SDIO_DATA1_GPIO_CLK_ENABLE()    do{__HAL_RCC_GPIOC_CLK_ENABLE();}while(0)
#define  SDIO_DATA2_GPIO_CLK_ENABLE()    do{__HAL_RCC_GPIOC_CLK_ENABLE();}while(0)
#define  SDIO_DATA3_GPIO_CLK_ENABLE()    do{__HAL_RCC_GPIOC_CLK_ENABLE();}while(0)
#define  SDIO_SCK_GPIO_CLK_ENABLE()      do{__HAL_RCC_GPIOC_CLK_ENABLE();}while(0)
#define  SDIO_CMD_GPIO_CLK_ENABLE()      do{__HAL_RCC_GPIOD_CLK_ENABLE();}while(0)


extern SD_HandleTypeDef xl_sdio_handle;
extern HAL_SD_CardInfoTypeDef xl_sd_info;


uint8_t xl_sdio_init(uint32_t sd_ClockDiv,uint32_t sd_bus_wide_bit);          /*SDIO初始化*/
uint8_t xl_sd_read_info(HAL_SD_CardInfoTypeDef* info);                        /*读SD卡信息*/
uint8_t xl_sd_read_CID(HAL_SD_CardCIDTypeDef* pCID);                          /*读SD卡CID*/
uint8_t xl_sd_write_data( uint8_t *databuf, uint32_t BlockAdd, uint32_t NumberOfBlocks, uint32_t Timeout);/*SD卡写数据函数*/
uint8_t xl_sd_read_data( uint8_t *databuf, uint32_t BlockAdd, uint32_t NumberOfBlocks ,uint32_t Timeout); /*SD卡读据函数*/


#endif







