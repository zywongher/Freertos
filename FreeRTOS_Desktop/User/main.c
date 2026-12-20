/**
 ****************************************************************************************************
 * @file        main.c
 * 主控芯片 STM32F407VET6 (适配 2.8寸 ILI9341 SPI 屏 320x240)
 ****************************************************************************************************
 */

#include "./SYSTEM/sys/sys.h"          /*自写系统相关文件*/
#include "./SYSTEM/usart/usart.h"      /*串口驱动*/
#include "./SYSTEM/delay/delay.h"      /*自写延迟驱动*/
#include "./BSP/LED/led.h"             /*LED灯驱动*/
#include "./BSP/LCD/lcd.h"             /*LCD液晶屏驱动*/
#include "./BSP/BEEP/beep.h"           /*蜂鸣器驱动*/
#include "./BSP/ES8388/es8388.h"       /*音频解码芯片驱动*/
#include "lvFreeRTOS_demos.h"          /*FreeRTOS应用代码 */
#include "lv_port_indev_template.h"    /*LVGL输入设备初始化相关代码*/
#include "lv_port_disp_template.h"     /*LVGL输出设备初始化相关代码*/
#include "lvgl.h"
#include "lvfreertosheap4.h"     /*重写RTOS内存管理*/
//#include "./BSP/KEY/key.h"     /*物理按键驱动*/
//#include "./BSP/SRAM/sram.h"    /*VET6无外部SRAM,已禁用*/
#include "./MALLOC/malloc.h"     /*内存管理*/
//#include "./BSP/TIMER/btim.h"
#include "ff.h"                       /*文件系统相关代码*/
#include "diskio.h"                   /*SD卡、TF卡驱动*/
#include "./FATFS/fattester.h"        /*文件系统相关代码*/
#include "./BSP/DS18B20/ds18b20.h"    /*温度传感器*/
#include "./BSP/PWR/pwr.h"            /*低功耗*/
#include "./BSP/LSENS/lsens.h"        /*光敏传感器*/
#include "./BSP/ST480MC/st480mc.h"    /*磁场监测（指南针）*/
#include "./BSP/TIM_REDET/tim_redet.h"/*红外遥控*/
const char *SRAM_NAME_BUF[SRAMBANK] = {" SRAMIN  ", " SRAMCCM ", " SRAMEX  "};

int main(void)
{

    HAL_Init();                         /* 初始化HAL库 */
    sys_stm32_clock_init(336, 8, 2, 7); /* 设置时钟,168Mhz */
    delay_init(168);                    /* 延时初始化 */
    usart_init(115200);                 /* 串口初始化为115200 */
    beep_init();                        /* 蜂鸣器初始化*/
    lsens_init();                       /* 初始化光敏传感器 */
    ds18b20_init();                     /* 温度传感器初始化 */
    my_st480mc_init();                  /* 磁场监测（指南针）*/
    st480mc_set_single_mode();          /* 设置磁场监测模式*/
    my_tim_init((168-1),10000);         /* 红外遥控器定时器输入捕获初始化*/
    my_wakeup_init();                   /* （低功耗：睡眠模式、停止模式、待机模式）唤醒引脚PA0初始化*/
    led_init();                         /* 初始化LED */
    //sram_init();                      /* VET6无外部SRAM,已禁用 */
    
     my_mem_init(SRAMIN);                /* 初始化内部SRAM内存池 */
     //my_mem_init(SRAMEX);            /* VET6无外部SRAM,已禁用 */
     my_mem_init(SRAMCCM);               /* 初始化内部CCM内存池 */
     //lv_prvHeapInit();                 /* 初始化LVGL自定义内存*/
    
    disk_initialize(SD_CARD);           /* 初始化TF卡*/
    disk_initialize(EX_FLASH);          /* 初始化外部Flash*/
    mf_init();                          /* 初始化文件系统，分配内存*/
    myf_mount();                        /* 为外部Flash注册工作区，立即注册*/    
      
	 lv_init();                          /*初始化LVGL*/
     lv_port_disp_init();                /*初始化LVGL显示部分模块*/
	 lv_port_indev_init();               /*初始化输入模块*//*因为GT911触控芯片iic引脚SDA及SCL未正确初始化，导致此句程序卡死*/
     
     xl_es8388_init();                   /*初始化es8388*/    
     es8388_spkvol_set(0);               /*设置喇叭音量为0，因为复位后es8388并没有断电，依然能发出声音，所以会出现噪声现象 */

     lv_FreeRTOS_demos();                /*开启FreeRTOS任务调度*/
        
  while(1)
	{
        /*此处代码无意义，开启FreeRTOS任务调度后再也不会执行到此处*/
	}
	
}


