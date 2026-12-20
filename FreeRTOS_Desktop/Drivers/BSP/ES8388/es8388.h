
/*****************ES8388音频解码芯片驱动********************/

#ifndef _ES8388_H
#define _ES8388_H

#include "stm32f4xx.h"
#include "./BSP/IIC/iic.h"

#define ES8388_ADDR      0x10       /* ES8388的器件地址,固定为0x10 */

#define ES8388_R0        0x00       /*ES8388控制寄存器1*/
#define ES8388_R1        0x01       /*ES8388控制寄存器2*/

#define ES8388_R2        0x02       /*ES8388 芯片电源管理控制寄存器*/
#define ES8388_R3        0x03       /*ES8388 ADC电源管理控制寄存器*/
#define ES8388_R4        0x04       /*ES8388 DAC电源管理控制寄存器*/

#define ES8388_R8        0x08       /*ES8388主模式控制寄存器*/

#define ES8388_R9        0x09       /*ES8388 ADC控制寄存器1*/
#define ES8388_R10       0x0A       /*ES8388 ADC控制寄存器2*/
#define ES8388_R12       0x0C       /*ES8388 ADC控制寄存器4*/
#define ES8388_R13       0x0D       /*ES8388 ADC控制寄存器5*/
#define ES8388_R16       0x10       /*ES8388 ADC控制寄存器8*/
#define ES8388_R17       0x11       /*ES8388 ADC控制寄存器9*/
#define ES8388_R18       0x12       /*ES8388 ADC控制寄存器10*/

#define ES8388_R23       0x17       /*ES8388 DAC控制寄存器1*/
#define ES8388_R24       0x18       /*ES8388 DAC控制寄存器2*/
#define ES8388_R26       0x1A       /*ES8388 DAC控制寄存器4*/
#define ES8388_R27       0x1B       /*ES8388 DAC控制寄存器5*/
#define ES8388_R29       0x1D       /*ES8388 DAC控制寄存器7*/
#define ES8388_R39       0x27       /*ES8388 DAC控制寄存器17*/
#define ES8388_R42       0x2A       /*ES8388 DAC控制寄存器20*/
#define ES8388_R43       0x2B       /*ES8388 DAC控制寄存器21*/

uint8_t xl_es8388_init(void);                          /* ES8388初始化 */
uint8_t es8388_write_reg(uint8_t reg, uint8_t val); /* ES8388写寄存器 */
uint8_t es8388_read_reg(uint8_t reg);               /* ES8388读寄存器 */
void es8388_i2s_cfg(uint8_t fmt, uint8_t len);      /* 设置I2S工作模式 */
void es8388_hpvol_set(uint8_t volume);              /* 设置耳机音量 */
void es8388_spkvol_set(uint8_t volume);             /* 设置喇叭音量 */
void es8388_3d_set(uint8_t depth);                  /* 设置3D环绕声 */
void es8388_adda_cfg(uint8_t dacen, uint8_t adcen); /* ES8388 DAC/ADC配置 */
void es8388_output_cfg(uint8_t o1en, uint8_t o2en); /* ES8388 DAC输出通道配置 */
void es8388_mic_gain(uint8_t gain);                 /* ES8388 MIC增益设置(MIC PGA增益) */
void es8388_alc_ctrl(uint8_t sel, uint8_t maxgain, uint8_t mingain);    /* ES8388 ALC设置 */
void es8388_input_cfg(uint8_t in);                  /* ES8388 ADC输出通道配置 */



#endif









