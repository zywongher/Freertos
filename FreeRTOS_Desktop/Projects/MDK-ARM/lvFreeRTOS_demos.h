#ifndef __LVFREERTOS_DEMOS_H
#define __LVFREERTOS_DEMOS_H

#include "FreeRTOSConfig.h"
#include "FreeRTOS.h"
#include "task.h"
#include "lv_port_indev_template.h"
#include "lvgl.h"
#include "lv_port_disp_template.h"
#include "./BSP/LED/led.h"
#include "./BSP/BEEP/beep.h"
#include "semphr.h"
/*#include "my_gui.h"*/

extern uint8_t enter__music_player;
extern TaskHandle_t task_music_handle;
void lv_FreeRTOS_demos(void);
extern TaskHandle_t task_beep_handle;/*freeRTOS蜂鸣器任务句柄*/
//extern SemaphoreHandle_t music_dma_semphr_one;/*音乐缓冲1填充数据的信号量*/
//extern SemaphoreHandle_t music_dma_semphr_two;/*音乐缓冲2填充数据的信号量*/

#endif




