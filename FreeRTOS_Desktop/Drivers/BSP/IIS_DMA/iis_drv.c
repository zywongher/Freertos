#include "./BSP/IIS_DMA/iis_drv.h"

I2S_HandleTypeDef g_i2s2_handle;

/**
 * 采样率计算公式:Fs=I2SxCLK/[256*(2*I2SDIV+ODD)]
 * I2SxCLK=(HSE/pllm)*PLLI2SN/PLLI2SR
 * 一般HSE=8Mhz 
 * pllm:在Sys_Clock_Set设置的时候确定，一般是8
 * PLLI2SN:一般是192~432
 * PLLI2SR:2~7
 * I2SDIV:2~255
 * ODD:0/1
 * I2S分频系数表@pllm=8,HSE=8Mhz,即vco输入频率为1Mhz
 * 表格式:采样率/10,PLLI2SN,PLLI2SR,I2SDIV,ODD
 */
const uint16_t I2S_PSC_TBL[][5]=
{
    {   800, 256, 5, 12, 1 },   /* 8Khz采样率 */
    {  1102, 429, 4, 19, 0 },   /* 11.025Khz采样率 */
    {  1600, 213, 2, 13, 0 },   /* 16Khz采样率 */
    {  2205, 429, 4,  9, 1 },   /* 22.05Khz采样率 */
    {  3200, 213, 2,  6, 1 },   /* 32Khz采样率 */
    {  4410, 271, 2,  6, 0 },   /* 44.1Khz采样率 */
    {  4800, 258, 3,  3, 1 },   /* 48Khz采样率 */
    {  8820, 316, 2,  3, 1 },   /* 88.2Khz采样率 */
    {  9600, 344, 2,  3, 1 },   /* 96Khz采样率 */
    { 17640, 361, 2,  2, 0 },   /* 176.4Khz采样率 */
    { 19200, 393, 2,  2, 0 },   /* 192Khz采样率 */
};


/*@brief  iis2初始化函数
 *@para   i2s_standard时序标准
 *@para   i2s_mode模式
 *@para   i2s_clock_polarity空闲时钟极性
 *@para   i2s_dataformat数据位数
 *@revl   HAL_OK初始化成功，或HAL_ERROR初始化失败
 */
HAL_StatusTypeDef iis2_init(uint32_t i2s_standard, uint32_t i2s_mode, uint32_t i2s_clock_polarity, uint32_t i2s_dataformat)
{
    IIS2_RCC_CLK_ENABLE();              /*使能iis2时钟*/
    HAL_StatusTypeDef  result=HAL_OK;
    //g_i2s2_handle.hdmatx
    
    SPI2->I2SCFGR |=(1<<11);                  /*设为iis模式*/
    SPI2->I2SCFGR |=(0x2<<8);                 /*设为iis主模式发送*/
    
    SPI2->I2SPR |=(1<<9);                     /*使能主时钟输出*/
    
    
    g_i2s2_handle.Instance=IIS2;
    g_i2s2_handle.Init.AudioFreq=I2S_AUDIOFREQ_DEFAULT;                     /*iis频率设为默认值*/
    g_i2s2_handle.Init.ClockSource=I2S_CLOCK_PLL;                           /*iis时钟源为锁相环PLL*/
    g_i2s2_handle.Init.CPOL=i2s_clock_polarity;                             /*空闲时低电平时钟极性*/
    g_i2s2_handle.Init.DataFormat=i2s_dataformat;                           /*16比特数据格式*/
    g_i2s2_handle.Init.MCLKOutput=I2S_MCLKOUTPUT_ENABLE;                    /*使能主时钟输出*/
    g_i2s2_handle.Init.Mode=i2s_mode;                                       /*主发送模式*/
    g_i2s2_handle.Init.Standard=i2s_standard;                               /*飞利浦时序标准*/
    g_i2s2_handle.Init.FullDuplexMode=I2S_FULLDUPLEXMODE_DISABLE;           /*全双工模式失能*/
    
    HAL_I2S_DeInit(&g_i2s2_handle);
    result=HAL_I2S_Init(&g_i2s2_handle);
//    __HAL_I2S_ENABLE(&g_i2s2_handle); /*使能iis*/
    __HAL_I2S_DISABLE(&g_i2s2_handle); /*使能iis*/
   // SPI2->CR2 |=(1<<1);                    /*使能iis2的DMA请求*/
    
    //printf("%d\r%d\r%d\r%d\r%d\r%d\r\n",SPI2->SR ,DMA1_Stream4->NDTR,SPI2->I2SPR,RCC->PLLI2SCFGR,DMA1_Stream4->FCR,DMA1->HISR);
//     if(SPI2->I2SCFGR & 0x00000001)
//     {
//       // printf("SPI2->I2SCFGR & 0x00000001\r\n");
//     }
    if(result !=HAL_OK)
    {
      return HAL_ERROR;
    }
    return HAL_OK;
}


/*@brief  iis2初始化回调函数
 *@hi2s   iis2句柄
 *revl    无
 */
void HAL_I2S_MspInit(I2S_HandleTypeDef *hi2s)
{
    GPIO_InitTypeDef gpio_init_struct;
    
    
    IIS_SDIN_RCC_CLK_ENABLE();          /*使能iis2输入引脚时钟*/
    IIS_SDOUT_RCC_CLK_ENABLE();         /*使能iis2输出引脚时钟*/
    IIS_MCLK_RCC_CLK_ENABLE();          /*使能iis2主时钟输出引脚*/
    IIS_SCLK_RCC_CLK_ENABLE();          /*使能iis2位时钟时钟*/
    IIS_LRCK_RCC_CLK_ENABLE();          /*使能iis2左右声道时钟*/
    
    gpio_init_struct.Alternate=GPIO_AF5_SPI2;
    gpio_init_struct.Mode=GPIO_MODE_AF_PP;
    gpio_init_struct.Pin= IIS_LRCK_GPIO_PIN;
    gpio_init_struct.Pull=GPIO_PULLUP;
    gpio_init_struct.Speed=GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(IIS_LRCK_GPIO,&gpio_init_struct);         /*iis2左右声道时钟引脚初始化*/
    
    gpio_init_struct.Mode=GPIO_MODE_AF_PP;
    gpio_init_struct.Pin=  IIS_SDIN_GPIO_PIN;
    HAL_GPIO_Init( IIS_SDIN_GPIO,&gpio_init_struct);      /*iis2输入引脚初始化*/   
    
    gpio_init_struct.Pin=IIS_MCLK_GPIO_PIN;
    HAL_GPIO_Init(IIS_MCLK_GPIO,&gpio_init_struct);    /*iis2输出主时钟引脚初始化*/
    
    gpio_init_struct.Pin=IIS_SCLK_GPIO_PIN;
    HAL_GPIO_Init(IIS_SCLK_GPIO,&gpio_init_struct);    /*iis2位时钟引脚初始化*/
    
    gpio_init_struct.Pin=IIS_SDOUT_GPIO_PIN;
    gpio_init_struct.Alternate=GPIO_AF6_I2S2ext;
    HAL_GPIO_Init(IIS_SDOUT_GPIO,&gpio_init_struct);    /*iis2输出引脚初始化*/ 
    

}


/*@brief  iis2锁相环时钟源设置函数，此函数需先于HAL_I2S_Init(&g_i2s2_handle)函数调用。
 *@pllN   iis2锁相环N倍频
 *@pllR   iis2锁相环R分频 
 *retval  HAL_OK成功，或HAL_ERROR失败
 */
 HAL_StatusTypeDef iis2_clksource_setting(uint32_t pllN ,uint32_t pllR)
{
    uint32_t N=pllN;
    uint32_t R=pllR;
    uint16_t timeout=0;            /*超时时间*/
    
    RCC->CR &=(~(1<<26));          /*关闭iis_pll锁相环*/
    RCC->PLLI2SCFGR=(N<<6);        /*设置iis2锁相环N倍频*/
    RCC->PLLI2SCFGR |=(R<<28);     /*设置iis2锁相环R分频*/
    RCC->CFGR &=(~(1<<23));        /*将位23置0，iis时钟源由pll提供*/
    RCC->CR |=(1<<26);             /*打开iis_pll锁相环*/
    while(!(RCC->CR&(1<<27)))      /*检查锁相环是否成功开启*/
    {
        timeout++;
        if(timeout==20000)
        {
            return HAL_ERROR;      /*锁相环开启失败*/
        }
    }

            return HAL_OK;         /*锁相环开启成功*/
}



/*@brief  iis2时钟发生器设置函数
 *@iis_ODD   iis2预分频器奇数因子
 *@iis_DIV   iis2线性预分频器 
 *@para   i2s_standard时序标准
 *@para   i2s_mode模式
 *@para   i2s_clock_polarity空闲时钟极性
 *@para   i2s_dataformat数据位数
 *retval  HAL_OK成功，或HAL_ERROR失败
 */
 HAL_StatusTypeDef iis2_clkcreater_setting(uint16_t iis_DIV ,uint16_t  iis_ODD)
{
    uint16_t ODD=iis_ODD;
    uint16_t DIV=iis_DIV;
    
    //HAL_I2S_DeInit(&g_i2s2_handle);   /*失能iis*/
    SPI2->I2SCFGR &=(~(1<<10));       /*失能iis*/
    SPI2->I2SPR &=(~(1<<8));       /*ODD位置0*/
    SPI2->I2SPR &=0xff00;           /*低7位DIV置0*/
    SPI2->I2SPR |=(ODD<<8);           /*设置ODD*/
    SPI2->I2SPR |=DIV;                /*设置DIV*/
    SPI2->I2SCFGR |=(1<<10);          /*使能iis*/
       
    return HAL_OK;                  /*锁相环开启成功*/
}

/**
 * @brief       设置I2S的采样率
 * @param       samplerate:采样率, 单位:Hz
 * @retval      0,设置成功
 *              1,无法设置
 */
uint8_t i2s_samplerate_set(uint32_t samplerate)
{   
    uint8_t i = 0; 
    uint32_t tempreg = 0;

    RCC_PeriphCLKInitTypeDef rcc_i2s_clk_init;

    for (i = 0; i < (sizeof(I2S_PSC_TBL) / 10); i++)    /* 看看该采样率是否可以支持 */
    {
        if ((samplerate / 10) == I2S_PSC_TBL[i][0])
        {
            break;
        }
    }
    if (i == (sizeof(I2S_PSC_TBL) / 10))
    {
        return 1;   /* 找不到 */
    }

    rcc_i2s_clk_init.PeriphClockSelection = RCC_PERIPHCLK_I2S;        /* 外设时钟源选择 */
    rcc_i2s_clk_init.PLLI2S.PLLI2SN = (uint32_t)I2S_PSC_TBL[i][1];    /* 设置PLLI2SN */
    rcc_i2s_clk_init.PLLI2S.PLLI2SR = (uint32_t)I2S_PSC_TBL[i][2];    /* 设置PLLI2SR */
    HAL_RCCEx_PeriphCLKConfig(&rcc_i2s_clk_init);                     /* 设置时钟 */

    RCC->CR |= 1 << 26;                 /* 开启I2S时钟 */
    while((RCC->CR & 1 << 27) == 0);    /* 等待I2S时钟开启成功. */
    tempreg = I2S_PSC_TBL[i][3] << 0;   /* 设置I2SDIV */
    tempreg |= I2S_PSC_TBL[i][4] << 8;  /* 设置ODD位 */
    tempreg |= 1 << 9;                  /* 使能MCKOE位,输出MCK */
    SPI2->I2SPR = tempreg;           /* 设置I2SPR寄存器 */

    return 0;
}


/**
  * @brief  I2S 时钟配置（针对 STM32F407，16kHz 立体声）
  * @retval HAL_OK 或 HAL_ERROR
  */
HAL_StatusTypeDef I2S_ClockConfig(void)
{
    RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};
    
    // 1. 配置 PLLI2S 时钟源
    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_I2S;
    PeriphClkInit.PLLI2S.PLLI2SN = 192;   // 倍频系数 N（取值范围 50~432）
    PeriphClkInit.PLLI2S.PLLI2SR = 3;     // 分频系数 R（取值范围 2~7）
    
    // 2. 应用配置（此函数内部会等待 PLLI2S 就绪）
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK) {
        return HAL_ERROR;
    }
    
    // 3. 等待 PLLI2S 时钟稳定（可选，HAL 函数已包含）
    // 直接读取 RCC->CR 的 PLLI2SRDY 位（Bit 27）可确认
    while (!(RCC->CR & RCC_CR_PLLI2SRDY)) {
        ; // 等待就绪
    }
    
    return HAL_OK;
}



