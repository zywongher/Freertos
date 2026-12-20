#include "./WAV_PLAYER/wav_player.h"
#include "lvFreeRTOS_demos.h"



FIL music_fil;
UINT bt;
__align(64) char music_buf_one[MUSIC_BUF_SIZE]__attribute__((at(0x2001C000))); ;/*起始地址定位至SRAM2的起始地址，用做音乐播放缓冲   */
 char *music_buf_two ;     /*起始地址定位至SRAM1，用做音乐播放缓冲*/
__WaveHeader_t wav_head;/*wav文件头结构体*/
__wavctrl  g_wav_info_struct;
music_operate_str music_opera_struct;


/*开始播放wav*/
void wav_play(void)
{
//    __HAL_I2S_CLEAR_UDRFLAG(&g_i2s2_handle);    /*清除标志*/
//    __HAL_I2S_CLEAR_OVRFLAG(&g_i2s2_handle);     /*清除标志*/
//    __HAL_DMA_CLEAR_FLAG(&g_dmaiis_handle,DMA_FLAG_TCIF1_5|DMA_FLAG_HTIF1_5|DMA_FLAG_TEIF1_5);   /*清除标志*/
//    __HAL_I2S_ENABLE(&g_i2s2_handle);
//    delay_ms(10);
//    xl_iic_send_byte( EEPROM_ES8388, ES8388_ADDR, ES8388_R0, 0x06);      /* 使能参考 500K驱动使能 （噪声校验），写入值0X00000110*/
//    delay_ms(10);
//    xl_iic_send_byte( EEPROM_ES8388, ES8388_ADDR, ES8388_R2, 0x30);
//    delay_ms(10);
    if(DMA_IIS_STREME->CR & (1<<19)) /*数据流CR寄存器第19位为1，即DMA正在操作的缓冲区为music_buf_two*/
    {
        if(music_opera_struct.current_DMAoperate_buf==1) /*上次操作的是buf1*/
        {
            while(DMA_IIS_STREME->CR & (1<<19))
            {
              vTaskDelay(5); /*空操作等待*/
            }
        }
        
    }
    else/*数据流CR寄存器第19位为0，即DMA正在操作的缓冲区为music_buf_one*/
    {
        if(music_opera_struct.current_DMAoperate_buf==2) /*上次操作的是buf2*/
        {
            while(DMA_IIS_STREME->CR & (1<<19))
            {
               vTaskDelay(5); /*空操作等待*/
            }
        }        
    
    }
             es8388_spkvol_set(g_wav_info_struct.music_current_sound);               /* 恢复喇叭音量*/
             es8388_adda_cfg(1, 0);              /* 开启DAC关闭ADC */
             es8388_output_cfg(1, 1);            /* 开启DAC选择通道输出 */            
             music_opera_struct.pause_play=1;
    
}

/*暂停播放wav*/
void wav_pause(void)
{
    es8388_spkvol_set(0);               /* 设置喇叭音量为0*/ 
    es8388_adda_cfg(0, 0);              /* 关闭启DAC关闭ADC */
    es8388_output_cfg(0, 0);            /* 关闭DAC选择通道输出 */
    music_opera_struct.current_DMAoperate_buf=1+(DMA_IIS_STREME->CR & (1<<19));/*数据流CR寄存器第19位为1，即DMA正在操作的缓冲区为music_buf_two*/
    music_opera_struct.last_state=0;/*标记上次属于暂停模式*/    
    music_opera_struct.pause_play=0;

}

void music_close_last_file(void)
{
    f_close(&music_fil); /*关闭文件*/
}

/*重新播放*/
void wav_paly_again(void)
{
    f_lseek(&music_fil,g_wav_info_struct.datastart);/*偏移到歌曲头部*/
    if(DMA_IIS_STREME->CR & (1<<19)) /*数据流CR寄存器第19位为1，即DMA正在操作的缓冲区为music_buf_two*/
    {
       f_read(&music_fil,music_buf_one,(MUSIC_BUF_SIZE),&bt);   /*读文件*/
    }
    else
    {
       f_read(&music_fil,music_buf_two,(MUSIC_BUF_SIZE),&bt);   /*读文件*/  
    }
    music_opera_struct.buf_changed_num=0;              /*已播放缓冲区次数设为0*/
}

/*关闭音频文件*/
void wav_close(void)
{
    wav_pause();/*暂停音乐*/
    delay_ms(10);/*等待10毫秒，防止正在读TF卡的时候关闭文件及缓存*/
    while(((SPI2->SR)&0x02)==0){/*等待发送缓冲区为空*/}
    __HAL_I2S_DISABLE(&g_i2s2_handle);    /*失能iis*/
    SPI2->CR2 &=~(1<<1);                    /*失能iis2的DMA请求*/
    __HAL_DMA_DISABLE(&g_dmaiis_handle);    /*失能DMA1*/
    es8388_spkvol_set(0);                   /* 设置喇叭音量设为0 */ 

    myfree(SRAMIN,music_buf_two);         /*释放内存*/
    f_close(&music_fil);                  /*关闭当前播放的wav文件*/
}

/*
 *@brief   获取指定WAV文件信息,函数运行结束后文件偏移置音频数据起始位置
 *@param    path为WAV文件路径
 *retval    返回0表示失败，返回1表示成功
 */
uint8_t wav_get_fmt_info(char*path)
{
    __HAL_DMA_DISABLE(&g_dmaiis_handle);          /*使能DMA*/
    __HAL_I2S_DISABLE(&g_i2s2_handle);            /*使能iis*/
     SPI2->CR2 &=~(1<<1);                          /*失能iis2的DMA请求*/
         
    
    ChunkRIFF chunkriff;
    ChunkDATA chunkdata;
    ChunkFMT  chunkfmt;
    
    uint32_t f_offset=0;          /*文件当前偏移量*/
    uint32_t i=0;               /*跳过指定块的循环次数，超过一定次数强制退出循环并报解码失败*/
    
    
    char* buf=(char*)&chunkriff;
    f_open(&music_fil,(TCHAR*)path,FA_READ);          /*只读方式打开WAV文件*/ /*f_lseek在纯写入模式下无效*/
    f_read(&music_fil,buf,12,&bt);                    /*读文件*/
    f_offset=12;                                      /*当前文件偏移量*/
    
    if(chunkriff.ChunkID==0x46464952)                 /*即为RIFF*/
    {
        if(chunkriff.Format==0x45564157)              /*即为wav格式*/
        {
            buf=(char*)&chunkdata;
            while(chunkdata.ChunkID!=0X20746D66)      /*如果不为"fmt ",即0X20746D66 */
            {
                i++;        /*循环次数*/
                f_offset+=8;/*当前文件偏移量*/
                f_read(&music_fil,buf,8,&bt);       /*读文件*/
                if(chunkdata.ChunkID!=0X20746D66)   /*不为"fmt ",即0X20746D66 */
                {
                    f_offset+=chunkdata.ChunkSize;  /*跳过该块*/
                    f_lseek(&music_fil,f_offset);            
                }
                if(i>400)
                {
                    //printf("FMT_chunk_faild\r\n");
                    return 0;/*解码失败*/
                }
            }

             buf=(char*)&chunkfmt;
             f_offset-=8;                     /*回退当前文件偏移量*/
             f_lseek(&music_fil,f_offset); 
             f_read(&music_fil,buf,24,&bt);   /*读文件获取fmt块数据，自定义fmt结构体占用24字节*/
             f_offset+=(chunkdata.ChunkSize+8);
             f_lseek(&music_fil,f_offset);    /*当前文件偏移量重设*/
            
            buf=(char*)&chunkdata;
            
            while(chunkdata.ChunkID!=0X61746164) /*如果不为"data ",即0X61746164*/
            {
                i++;        /*循环次数*/
                f_offset+=8;/*当前文件偏移量*/
                f_read(&music_fil,buf,8,&bt);       /*读文件*/
                if(chunkdata.ChunkID!=0X61746164)   /*不为"data ",即0X61746164 */
                {
                    f_offset+=chunkdata.ChunkSize;  /*跳过该块*/
                    f_lseek(&music_fil,f_offset);            
                }
                if(i>400)
                {
                    //printf("DATA_chunk_faild\r\n");
                    return 0;/*解码失败*/
                }
            }            
        }
    }

     
     g_wav_info_struct.audioformat=chunkfmt.AudioFormat;                /*音频格式：线性PCM或非线性PCM*/
     g_wav_info_struct.bitrate=chunkfmt.ByteRate*8;                     /*码率*/
     g_wav_info_struct.blockalign=chunkfmt.BlockAlign;                  /*块对齐*/
     g_wav_info_struct.bps=chunkfmt.BitsPerSample;                      /*采样位数*/
     g_wav_info_struct.cursec=0;                                        /*当前已播放时长设为0*/
     g_wav_info_struct.datasize=chunkdata.ChunkSize;                    /*音频数据总字节*/
     g_wav_info_struct.datastart=f_offset;                              /*数据开始位置，即数据帧在文件中的偏移量*/
     g_wav_info_struct.nchannels=chunkfmt.NumOfChannels;                /*声道数量*/
     g_wav_info_struct.samplerate=chunkfmt.SampleRate;                  /*采样率*/
     g_wav_info_struct.totsec=chunkdata.ChunkSize/(chunkfmt.ByteRate);  /*总时长等于"音频数据总字节"数除以"字节速率"*/
     music_opera_struct.buf_cge_num=(chunkdata.ChunkSize/(16*1024));     /*"音频数据总字节"数除以"一个缓冲区大小（16*1024）*/
     music_opera_struct.buf_changed_num=0;                               /*已播放缓冲区数据次数标记为0*/

     music_set_info_lb( g_wav_info_struct);            /*在音乐播放器面板中显示音频信息*/
        
        f_read(&music_fil,music_buf_one,(MUSIC_BUF_SIZE),&bt);   /*读文件*/
        f_read(&music_fil,music_buf_two,(MUSIC_BUF_SIZE),&bt);   /*读文件*/

     es8388_adda_cfg(1, 0);               /* 开启DAC关闭ADC */
     es8388_output_cfg(1, 1);             /* DAC选择通道输出 */
     es8388_i2s_cfg(0, 3);                /* R23,ES8388工作模式设置 */

          return 1;
}     

/*
 *重新初始化I2S/DMA以及配置I2S的锁相环、时钟发生器
 */
void music_config_I2S_DMA(void)
{

    iis2_init(I2S_STANDARD_PHILIPS,I2S_MODE_MASTER_TX,I2S_CPOL_LOW,I2S_DATAFORMAT_16B_EXTENDED);/*初始化iis*/  /* 飞利浦标准,主机发送,时钟低电平有效,16位扩展帧长度 */
    i2s_samplerate_set(g_wav_info_struct.samplerate);                           /*iis锁相环及iis时钟发生器设置*/
    my_dmaiis_init((uint8_t*)music_buf_one , (uint8_t*)music_buf_two, (MUSIC_BUF_SIZE)/2);  /*初始化DMA*/ 
     
     __HAL_I2S_CLEAR_UDRFLAG(&g_i2s2_handle);     /*清除标志*/
     __HAL_I2S_CLEAR_OVRFLAG(&g_i2s2_handle);     /*清除标志*/
     __HAL_DMA_CLEAR_FLAG(&g_dmaiis_handle,DMA_FLAG_TCIF1_5|DMA_FLAG_HTIF1_5|DMA_FLAG_TEIF1_5);   /*清除标志*/

     __HAL_I2S_ENABLE(&g_i2s2_handle);            /*使能iis*/
     SPI2->CR2 |=(1<<1);                          /*使能iis2的DMA请求*/
     __HAL_DMA_ENABLE(&g_dmaiis_handle);          /*使能DMA*/
     
}


void change_buf_for_TF(uint8_t buf_num)
{
    uint32_t bt;
    if(buf_num==1)
    {
        f_read(&music_fil,music_buf_one,(MUSIC_BUF_SIZE),&bt);   /*读文件*/
    }
    else  if(buf_num==2)
    {
        f_read(&music_fil,music_buf_two,(MUSIC_BUF_SIZE),&bt);   /*读文件*/
    }
}

/*
 *@brief    向音乐缓冲区填0
 *@param    num音乐缓冲的编号
 *@retval 无
 */
 void music_set_zero_for_buf(uint8_t num)
 {
    uint16_t i;
    uint32_t*buf;
     
     if(num==1)/*待填充的缓冲区为music_buf_one*/
    {
        buf=(uint32_t*)music_buf_one;
    }
    else if(num==2)/*待填充的缓冲区为music_buf_two*/
    {
        buf=(uint32_t*)music_buf_two;
    }
    
    for(i=0;i<4*1024;i++)
    {
        buf[i]=0;
    }
    
     
 
 }






