#include "./BSP/SDIO/sdio.h"


SD_HandleTypeDef xl_sdio_handle;
HAL_SD_CardInfoTypeDef xl_sd_info;

/*
 *@brief SD卡初始化函数
 *@param sd_ClockDiv，SD卡时钟等于适配器时钟48MHZ/(2+sd_ClockDiv),SD卡运行时钟不大于25MHZ，初始化时钟不大于400KHZ
 *
 *  SD传输时钟分频，由于HAL库运行效率低，很容易产生上溢（读SD卡时）/下溢错误（写SD卡时）
 *  使用4bit模式时，需降低SDIO时钟频率，将该宏改为 1，SDIO时钟频率：48/( sd_ClockDiv + 2 ) = 16M * 4bit = 64Mbps 
 *  使用1bit模式时，该宏SDIO_TRANSF_CLK_DIV改为 0，SDIO时钟频率：48/( sd_ClockDiv + 2 ) = 24M * 1bit = 24Mbps 
 *
 *@param sd_bus_wide_bit sd卡数据线数量模式，有1条，有4条模式
 *@retvl 0初始化成功，1初始化失败，2设置数据线数量模式失败
 */

uint8_t xl_sdio_init(uint32_t sd_ClockDiv,uint32_t sd_bus_wide_bit)
{
    uint8_t err;
    
    xl_sdio_handle.Instance=SDIO;
    xl_sdio_handle.Init.BusWide=SDIO_BUS_WIDE_1B;
    xl_sdio_handle.Init.ClockBypass=SDIO_CLOCK_BYPASS_DISABLE;
    xl_sdio_handle.Init.ClockDiv=sd_ClockDiv;
    xl_sdio_handle.Init.ClockEdge=SDIO_CLOCK_EDGE_RISING;
    xl_sdio_handle.Init.ClockPowerSave=SDIO_CLOCK_POWER_SAVE_DISABLE;
    xl_sdio_handle.Init.HardwareFlowControl=SDIO_HARDWARE_FLOW_CONTROL_DISABLE;    
    
    err=HAL_SD_Init(&xl_sdio_handle);/*该函数不理会上述初始化参数，而是使用内部默认参数*/
    if(err !=HAL_OK)
    {
        return 1;/*初始化失败*/
    }
    
    
        HAL_SD_GetCardInfo(&xl_sdio_handle,&xl_sd_info);/*获取SD卡信息*/
        err=HAL_SD_ConfigWideBusOperation(&xl_sdio_handle,sd_bus_wide_bit);/*设置数据线数量模式*/
    if(err !=HAL_OK)
    {
        return 2;/*数据线数量模式设置失败*/
    }
    return 0;/*初始化成功*/
}

 void HAL_SD_MspInit(SD_HandleTypeDef *hsd)
 {
    GPIO_InitTypeDef sdio_gpio_init_handle; 
     
    SDIO_CLK_ENABLE();
    SDIO_DATA0_GPIO_CLK_ENABLE();   
    SDIO_DATA1_GPIO_CLK_ENABLE();    
    SDIO_DATA2_GPIO_CLK_ENABLE();    
    SDIO_DATA3_GPIO_CLK_ENABLE();    
    SDIO_SCK_GPIO_CLK_ENABLE();      
    SDIO_CMD_GPIO_CLK_ENABLE();
     
     
    sdio_gpio_init_handle.Alternate=GPIO_AF12_SDIO;
    sdio_gpio_init_handle.Mode=GPIO_MODE_AF_PP;
    sdio_gpio_init_handle.Pin=SDIO_SCK_PIN;
    sdio_gpio_init_handle.Pull=GPIO_PULLUP;
    sdio_gpio_init_handle.Speed=GPIO_SPEED_FREQ_HIGH;     
     
    HAL_GPIO_Init(SDIO_SCK_GPIO,&sdio_gpio_init_handle); /*时钟线初始化*/
     
    sdio_gpio_init_handle.Pin=SDIO_CMD_PIN;
   // sdio_gpio_init_handle.Mode=GPIO_MODE_AF_OD; 
    HAL_GPIO_Init(SDIO_CMD_GPIO,&sdio_gpio_init_handle); /*命令线初始化*/
    
    sdio_gpio_init_handle.Pin=SDIO_DATA0_PIN;
   // sdio_gpio_init_handle.Mode=GPIO_MODE_AF_OD;
    HAL_GPIO_Init(SDIO_DATA0_GPIO,&sdio_gpio_init_handle); /*数据线0初始化*/

    sdio_gpio_init_handle.Pin=SDIO_DATA1_PIN;
   // sdio_gpio_init_handle.Mode=GPIO_MODE_AF_OD;
    HAL_GPIO_Init(SDIO_DATA1_GPIO,&sdio_gpio_init_handle); /*数据线1初始化*/
    
    sdio_gpio_init_handle.Pin=SDIO_DATA2_PIN;
  //  sdio_gpio_init_handle.Mode=GPIO_MODE_AF_OD;
    HAL_GPIO_Init(SDIO_DATA2_GPIO,&sdio_gpio_init_handle); /*数据线2初始化*/   
 
    sdio_gpio_init_handle.Pin=SDIO_DATA3_PIN;
  //  sdio_gpio_init_handle.Mode=GPIO_MODE_AF_OD;
    HAL_GPIO_Init(SDIO_DATA3_GPIO,&sdio_gpio_init_handle); /*数据线3初始化*/ 
    /*数据线及命令线在接收数据及响应时，会自动切换为浮空输入模式，硬件自动完成。*/
     
 }
     
 
 /*
  *@brief 读SD卡信息函数
  *
  *@param info sd卡信息结构体指针
  *@retvl 0读取信息成功，1读取信息失败
  */
 uint8_t xl_sd_read_info(HAL_SD_CardInfoTypeDef* info) 
 {
    uint8_t err;
     
    err=HAL_SD_GetCardInfo(&xl_sdio_handle,info);/*获取SD卡信息*/
    if(err !=HAL_OK)
    {
        return 1;/*读SD卡信息失败*/
    }
    return 0;/*读SD卡信息成功*/
 }

 
 
 /*
  *@brief 读SD卡CID信息函数
  *
  *@param pCID sd卡CID信息结构体指针
  *@retvl 0读取pCID信息成功，1读取pCID信息失败
  */
 uint8_t xl_sd_read_CID(HAL_SD_CardCIDTypeDef* pCID)
 {
    uint8_t err;
     
    err=HAL_SD_GetCardCID(&xl_sdio_handle,pCID); 
    if(err !=HAL_OK)
    {
        return 1;/*读SD卡CID信息失败*/
    }
    return 0;/*读SD卡CID信息成功*/    
     
 }
 
 
 
 
 /*
  *@brief SD卡写数据函数
  *@param databuf数据缓冲区
  *@param BlockAdd 写入SD卡数据块地址
  *@param NumberOfBlocks 写入SD卡数据块的数量
  *@param Timeout 写入SD卡超时时间 
  *@retvl 0写入成功，1写入超时
  */
 uint8_t xl_sd_write_data( uint8_t *databuf, uint32_t BlockAdd, uint32_t NumberOfBlocks, uint32_t Timeout)
 {
    uint8_t err;
     
    err=HAL_SD_WriteBlocks(&xl_sdio_handle, (uint8_t*)databuf,  BlockAdd,  NumberOfBlocks,  Timeout);
    if(err !=HAL_OK)
    {
        return 1;/*SD卡写入超时*/
    }
    return 0;/*SD卡写入成功*/    
     
 }
 

  /*
  *@brief 读SD卡数据函数
  *@param databuf数据缓冲区
  *@param BlockAdd SD卡读数据块地址
  *@param NumberOfBlocks 读取SD卡数据块的数量
  *@param Timeout 读SD卡超时时间 
  *@retvl 0读数据成功，1读数据失败
  */
 uint8_t xl_sd_read_data( uint8_t *databuf, uint32_t BlockAdd, uint32_t NumberOfBlocks ,uint32_t Timeout )
 {
    uint8_t err;
     
    err=HAL_SD_ReadBlocks(&xl_sdio_handle, (uint8_t *)databuf,  BlockAdd,  NumberOfBlocks, Timeout);
    if(err !=HAL_OK)
    {
        return 1;/*SD卡读失败*/
    }
    return 0;/*SD卡读成功*/    
     
 }
 
 
 
 
 
 
 