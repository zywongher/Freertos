#ifndef _WAV_PLAYER_H
#define _WAV_PLAYER_H

#include "stm32f4xx.h"
#include "stm32f407xx.h"
#include "ff.h"
#include "./BSP/ES8388/es8388.h"
#include "./BSP/IIS_DMA/dma1.h"
#include "./BSP/IIS_DMA/iis_drv.h"
#include "./MALLOC/malloc.h"
#include "./BSP/ES8388/es8388.h"
#include "my_gui.h"
#include "FreeRTOS.h"

#define MUSIC_BUF_SIZE    16*1024         /*单位为字节*/

typedef __PACKED_STRUCT
{
    uint32_t ChunkID;           /* chunk id;这里固定为"RIFF",即0X46464952 */
    uint32_t ChunkSize ;        /* 集合大小;文件总大小-8 */
    uint32_t Format;            /* 格式;WAVE,即0X45564157 */
}ChunkRIFF;     /* RIFF块 */

typedef __PACKED_STRUCT
{
    uint32_t ChunkID;           /* chunk id;这里固定为"fmt ",即0X20746D66 */
    uint32_t ChunkSize ;        /* 子集合大小(不包括ID和Size);这里为:20. */
    uint16_t AudioFormat;       /* 音频格式;0X01,表示线性PCM;0X11表示IMA ADPCM */
    uint16_t NumOfChannels;     /* 通道数量;1,表示单声道;2,表示双声道; */
    uint32_t SampleRate;        /* 采样率;0X1F40,表示8Khz */
    uint32_t ByteRate;          /* /字节速率; */
    uint16_t BlockAlign;        /* 块对齐(字节); */
    uint16_t BitsPerSample;     /* 单个采样数据大小;4位ADPCM,设置为4 */
//  uint16_t ByteExtraData;     /* 附加的数据字节;2个; 线性PCM,没有这个参数 */
}ChunkFMT;      /* fmt块 */

typedef __PACKED_STRUCT 
{
    uint32_t ChunkID;           /* chunk id;这里固定为"fact",即0X74636166; */
    uint32_t ChunkSize ;        /* 子集合大小(不包括ID和Size);这里为:4. */
    uint32_t NumOfSamples;      /* 采样的数量; */
}ChunkFACT;     /* fact块 */

typedef __PACKED_STRUCT 
{
    uint32_t ChunkID;           /* chunk id;这里固定为"LIST",即0X74636166; */
    uint32_t ChunkSize ;        /* 子集合大小(不包括ID和Size);这里为:4. */
}ChunkLIST;     /* LIST块 */

typedef __PACKED_STRUCT 
{
    uint32_t ChunkID;           /* chunk id;这里固定为"data",即0X5453494C */
    uint32_t ChunkSize ;        /* 子集合大小(不包括ID和Size) */
}ChunkDATA;     /* data块 */

typedef __PACKED_STRUCT
{ 
    ChunkRIFF riff;             /* riff块 */
    ChunkFMT fmt;               /* fmt块 */
//  ChunkFACT fact;             /* fact块 线性PCM,没有这个结构体 */
    ChunkDATA data;             /* data块 */
}__WaveHeader_t;  /* wav头 */

typedef __PACKED_STRUCT
{ 
    uint16_t audioformat;       /* 音频格式;0X01,表示线性PCM;0X11表示IMA ADPCM */
    uint16_t nchannels;         /* 通道数量;1,表示单声道;2,表示双声道; */
    uint16_t blockalign;        /* 块对齐(字节); */
    uint32_t datasize;          /* WAV数据大小 */

    uint32_t totsec ;           /* 整首歌时长,单位:秒 */
    uint32_t cursec ;           /* 当前播放时长 */

    uint32_t bitrate;           /* 比特率(位速) */
    uint32_t samplerate;        /* 采样率 */
    uint16_t bps;               /* 位数,比如16bit,24bit,32bit */

    uint32_t datastart;         /* 数据帧开始的位置(在文件里面的偏移) */
    uint8_t  music_current_sound;/*当前音量；音量范围0~33*/
    
}__wavctrl;     /* wav 播放控制结构体 */ 

typedef struct
{
    uint32_t buf_cge_num;       /*缓冲区需要填充数据的次数*/
    uint32_t buf_changed_num;   /*已播放缓冲区数据的次数*/
    uint8_t  music_play_end;    /*音乐播放结束:0表示未结束、1表示结束*/    
    uint8_t pause_play;          /*为0则暂停播放，为1则开始播放*/
    uint8_t last_state;         /*0上次处于暂停模式，1上次属于播放模式*/
    uint8_t music_mode;         /*播放模式：0单曲循环，1全局循环*/
    uint8_t current_DMAoperate_buf;/*当前DAM正在操作的音频缓存编号,1正在操作的是music_buf_one，2正在操作的是music_buf_two*/
    uint8_t music_read_file;     /*0当前未读音频文件 1当前正在读音频文件*/

}music_operate_str;/*音乐操作结构体*/


uint8_t wav_decode_init(uint8_t* fname, __wavctrl* wavx);           /* WAV解析初始化 */
uint32_t wav_buffill(uint8_t *buf, uint16_t size, uint8_t bits);    /* 填充buf */
void wav_i2s_dma_tx_callback(void);     /* WAV播放时,I2S DMA传输回调函数 */
uint8_t wav_play_song(uint8_t* fname);  /* 播放某个WAV文件 */

extern __wavctrl  g_wav_info_struct;
extern music_operate_str music_opera_struct;
extern  char *music_buf_two ;     /*起始地址定位至SRAM1，用做音乐播放缓冲*/

uint8_t wav_get_fmt_info(char*path);
void change_buf_for_TF(uint8_t buf_num);
void wav_play(void); /*开始播放wav*/
void wav_pause(void); /*暂停播放wav*/
void wav_close(void);/*关闭音频文件*/
void wav_paly_again(void);/*重新播放*/
void music_set_info_lb(__wavctrl wav_struct);
void music_set_zero_for_buf(uint8_t num);
void music_config_I2S_DMA(void);
void music_close_last_file(void);

#endif









