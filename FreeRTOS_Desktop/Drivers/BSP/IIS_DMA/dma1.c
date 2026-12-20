#include "./BSP/IIS_DMA/dma1.h"
#include "./WAV_PLAYER/wav_player.h"
#include "lvFreeRTOS_demos.h"
#include "semphr.h"
#include "stm32f4xx_hal_cortex.h"
DMA_HandleTypeDef g_dmaiis_handle;

extern TaskHandle_t task_music_handle;  /*该句柄定义在lvFreeRTOS_demos.c*/

/*
 *@brief    iis2初始化函数
 *@param    buf0缓冲区0地址
 *@param    buf1缓冲区1地址
 *@param    num每次传输数据量
 *@retval   HAL_OK初始化成功，或HAL_ERROR初始化失败
 */
HAL_StatusTypeDef my_dmaiis_init(uint8_t* buf0, uint8_t *buf1, uint32_t num)
{
    __HAL_RCC_DMA1_CLK_ENABLE();
    __HAL_LINKDMA(&g_i2s2_handle,hdmatx,g_dmaiis_handle);
    
    g_dmaiis_handle.Instance=DMA_IIS_STREME;                                /*DMA数据流4*/
    g_dmaiis_handle.Init.Channel=DMA_IIS_CHANNEL;                           /*DMA通道0*/
    g_dmaiis_handle.Init.Direction=DMA_MEMORY_TO_PERIPH;                    /*DMA数据搬运方向为内存到外设*/
    g_dmaiis_handle.Init.FIFOMode=DMA_FIFOMODE_ENABLE;                     /*不开启FIFO模式*/
    g_dmaiis_handle.Init.FIFOThreshold=DMA_FIFO_THRESHOLD_FULL;             /*FIFO模式未开启此配置无效*/
    g_dmaiis_handle.Init.MemBurst=DMA_MBURST_INC8;                         /*DMA内存8节拍突发传输，每节拍一个2字节16bit等于数据宽度*/
    g_dmaiis_handle.Init.MemDataAlignment=DMA_MDATAALIGN_HALFWORD;          /*内存数据宽度为半字（16bit位）*/
    g_dmaiis_handle.Init.MemInc=DMA_MINC_ENABLE;                            /*使能内存地址自增*/
    g_dmaiis_handle.Init.Mode=DMA_CIRCULAR;                                 /*DMA循环传输模式*/
    g_dmaiis_handle.Init.PeriphBurst=DMA_PBURST_SINGLE;                     /*外设单次突发传输*/
    g_dmaiis_handle.Init.PeriphDataAlignment=DMA_PDATAALIGN_HALFWORD;       /*外设数据宽度为半字（16bit位）*/
    g_dmaiis_handle.Init.PeriphInc=DMA_PINC_DISABLE;                        /*失能外设地址自增*/
    g_dmaiis_handle.Init.Priority=DMA_PRIORITY_VERY_HIGH;                        /*该数据流与通道优先级设为非常高*/  

    HAL_DMA_DeInit(&g_dmaiis_handle);   /*先清除以前的设置*/
    HAL_DMA_Init(&g_dmaiis_handle);     /*DMA初始化*/
//    
//    DMA1_Stream4->PAR = (uint32_t)&SPI2->DR;  // 外设地址
//    DMA1_Stream4->M0AR = (uint32_t)buf0;      // 内存地址（只用 M0AR）
//    DMA1_Stream4->NDTR = 4*1024;              // 半字个数（如 8192）
    HAL_DMAEx_MultiBufferStart(&g_dmaiis_handle,(uint32_t)buf0,(uint32_t)&SPI2->DR,(uint32_t)buf1,num);   /*开启双缓冲模式*/  /*内部代码已使能DMA*/
    
     delay_us(10);                                                                                        /* 10us延时，防止-O2优化出问题 */
    __HAL_DMA_ENABLE_IT(&g_dmaiis_handle,DMA_IT_TC);                                                      /*开启DMA传输完成中断*/
    __HAL_DMA_CLEAR_FLAG(&g_dmaiis_handle, DMA_FLAG_TCIF0_4);                                             /* 清除DMA传输完成中断标志位 */
    
    //HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4);   /*设置中断分组*/
    HAL_NVIC_SetPriority(DMA_IIS_IRQn,2,0);                                                               /*抢占优先级为2，响应优先级为0*/
    HAL_NVIC_EnableIRQ(DMA_IIS_IRQn);                                                                     /*使能dma1中断*/
    
    __HAL_DMA_DISABLE(&g_dmaiis_handle); 
//    __HAL_DMA_ENABLE(&g_dmaiis_handle); /*使能DMA1*/    

    return HAL_OK;
}


 extern uint8_t music_notify;/*此变量在lv_FreeRTOS_demos.c中定义*/
/*
 * @brief       DMA1 中断服务函数
 * @param       无
 * @retval      无
 */
void DMA_IIS_IRQHandler(void)
{   
    if (__HAL_DMA_GET_FLAG(&g_dmaiis_handle, DMA_FLAG_TCIF0_4) != RESET)   /* DMA传输完成 */
    {
        __HAL_DMA_CLEAR_FLAG(&g_dmaiis_handle, DMA_FLAG_TCIF0_4);          /* 清除DMA传输完成中断标志位 */
        __HAL_I2S_CLEAR_UDRFLAG(&g_i2s2_handle);     /*清除IIS标志*/
        __HAL_I2S_CLEAR_OVRFLAG(&g_i2s2_handle);     /*清除IIS标志*/
        
        if(music_opera_struct.pause_play)   /*当前为播放模式*/
        {
            
            if(DMA_IIS_STREME->CR & (1<<19)) /*数据流CR寄存器第19位为1，即DMA正在操作的缓冲区为music_buf_two*/
            {   
                music_notify=1;  /*通知值为1，发送填充music_buf_one指令*/
            }
            else                             /*数据流CR寄存器第19位为0，即DMA正在操作的缓冲区为music_buf_one*/
            {
                music_notify=2; /*通知值为2,发送填充music_buf_two指令*/
            }            
            music_opera_struct.last_state=1;
            music_opera_struct.buf_changed_num++;/*已播放缓冲次数加1*/
        }
       
    }
} 






