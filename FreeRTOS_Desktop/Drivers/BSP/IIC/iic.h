#ifndef __IIC_H
#define __IIC_H

#include "stm32f4xx.h"
#include "./SYSTEM/delay/delay.h"
#include "./SYSTEM/usart/usart.h"

#define   IIC_DEBUG              0       /*为0则不使能串口打印iic调试信息*/
#define   EEPROM_ES8388          0       /*EEPROM_ES8388_ST480MC公用设备号/这三个设备共用时钟、数据引脚*/
#define   GT911                  1       /*GT911设备号*/

/********************************************EEPROM/ES8388/ST480MC的IIC驱动code_start*******************************************************************/

#define   SCL_PIN           GPIO_PIN_8
#define   SCL_GPIO          GPIOB
#define   SDA_PIN           GPIO_PIN_9
#define   SDA_GPIO          GPIOB

#define   SCL_HIGH()        do{HAL_GPIO_WritePin(SCL_GPIO,SCL_PIN,GPIO_PIN_SET);}while(0)           /*时钟线电平拉高*/
#define   SCL_LOW()         do{HAL_GPIO_WritePin(SCL_GPIO,SCL_PIN,GPIO_PIN_RESET);}while(0)         /*时钟线电平拉低*/
#define   SDA_HIGH()        do{HAL_GPIO_WritePin(SDA_GPIO,SDA_PIN,GPIO_PIN_SET);}while(0)           /*数据线电平拉高*/
#define   SDA_LOW()         do{HAL_GPIO_WritePin(SDA_GPIO,SDA_PIN,GPIO_PIN_RESET);}while(0)         /*数据线电平拉低*/

#define   SDA_ReadPin()     HAL_GPIO_ReadPin(SDA_GPIO,SDA_PIN)

#define   __HAL_RCC_IICSDA_CLK_ENABLE()                  __HAL_RCC_GPIOB_CLK_ENABLE();               /*使能EEPROM_ES8388SDA引脚*/
#define   __HAL_RCC_IICSCL_CLK_ENABLE()                  __HAL_RCC_GPIOB_CLK_ENABLE();               /*使能EEPROM_ES8388SCL引脚*/

/********************************************EEPROM/ES8388/ST480MC的IIC驱动code_end*******************************************************************/


/********************************************GT911的IIC驱动code_start*******************************************************************/

#define   GT911SCL_PIN           GPIO_PIN_10
#define   GT911SDA_PIN           GPIO_PIN_11
#define   GT911SCL_GPIO          GPIOB
#define   GT911SDA_GPIO          GPIOB


#define   GT911SCL_HIGH()        do{HAL_GPIO_WritePin(GT911SCL_GPIO,GT911SCL_PIN,GPIO_PIN_SET);}while(0)
#define   GT911SCL_LOW()         do{HAL_GPIO_WritePin(GT911SCL_GPIO,GT911SCL_PIN,GPIO_PIN_RESET);}while(0)
#define   GT911SDA_HIGH()        do{HAL_GPIO_WritePin(GT911SDA_GPIO,GT911SDA_PIN,GPIO_PIN_SET);}while(0)
#define   GT911SDA_LOW()         do{HAL_GPIO_WritePin(GT911SDA_GPIO,GT911SDA_PIN,GPIO_PIN_RESET);}while(0)

#define   GT911SDA_ReadPin()     HAL_GPIO_ReadPin(GT911SDA_GPIO,GT911SDA_PIN)

#define   __HAL_RCC_GT911SDA_CLK_ENABLE()                  __HAL_RCC_GPIOB_CLK_ENABLE();               /*使能GT911SDA引脚*/
#define   __HAL_RCC_GT911SCL_CLK_ENABLE()                  __HAL_RCC_GPIOB_CLK_ENABLE();               /*使能GT911SCL引脚*/
/*错误地将GT911触控芯片的iic_SDA线的GPIOF写成了GPIOB，
导致显示器白屏，原因是卡在了LVGL设备注册的lv_port_indev_init();中的indev_touchpad = lv_indev_drv_register(&indev_drv);*/
/*开始以为是系统栈及任务栈不够，然后怀疑是lv_port_indev_init();中的某个指针为NULL，以为是LVGL内存分配失败*/
/*心态转变：去找那些最不可能导致卡死的原因，只记得自己改过官方驱动，就去细看驱动*/

/********************************************GT911的IIC驱动code_end*******************************************************************/


void my_iic_init(uint8_t device);
void xl_iic_start(uint8_t device);
void xl_iic_stop(uint8_t device);
void xl_iic_ack(uint8_t device);
void xl_iic_nack(uint8_t device);
uint8_t xl_iic_wait_ack(uint8_t device);
uint8_t xl_iic_read_byte(uint8_t device);
void xl_iic_write_byte(uint8_t device,uint8_t dat);
void xl_iic_send_byte(uint8_t device,uint8_t device_addr,uint8_t device_mem_addr,uint8_t data);
uint8_t xl_iic_recieve_byte(uint8_t device,uint8_t device_addr,uint8_t device_mem_addr);


#endif










