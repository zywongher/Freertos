#ifndef _DMA1_H
#define _DMA1_H

#include "stm32f4xx.h"
#include "./BSP/IIS_DMA/iis_drv.h"

#define DMA_IIS_STREME       DMA1_Stream4
#define DMA_IIS_CHANNEL      DMA_CHANNEL_0
#define DMA_IIS_IRQn         DMA1_Stream4_IRQn
#define DMA_IIS_IRQHandler   DMA1_Stream4_IRQHandler

extern DMA_HandleTypeDef g_dmaiis_handle;

HAL_StatusTypeDef my_dmaiis_init(uint8_t* buf0, uint8_t *buf1, uint32_t num);

#endif










