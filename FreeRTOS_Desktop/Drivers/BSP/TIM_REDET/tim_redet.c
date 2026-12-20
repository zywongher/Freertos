#include "./BSP/TIM_REDET/tim_redet.h"

    uint8_t g_period_num=0;         /*定时器溢出次数*/
    uint32_t g_capture_data=0;      /*捕获数据缓冲*/
    uint8_t g_capture_sta =0x00;    /*捕获状态位*/
    uint32_t capture_time=0;        /*捕获时间*/

/*g_capture_sta每一位讲解
 *bit7  为1则说明已接收到起始码
 *bit6  为1则说明之前已接收到上升沿
 *bit5  ~0  用来记录接收到数据位的个数
 *bit4 
 *bit3 
 *bit2
 *bit1
 *bit0
 */


TIM_HandleTypeDef g_tim_handle;

void my_tim_init(uint16_t psc ,uint16_t arr)
{
	__HAL_RCC_TIM1_CLK_ENABLE();
	
	g_tim_handle.Instance=TIM1;
	g_tim_handle.Init.AutoReloadPreload=TIM_AUTORELOAD_PRELOAD_ENABLE;
	g_tim_handle.Init.ClockDivision=TIM_CLOCKDIVISION_DIV1;
	g_tim_handle.Init.CounterMode=TIM_COUNTERMODE_UP;
	g_tim_handle.Init.Period=arr;
	g_tim_handle.Init.Prescaler=psc;
	
  HAL_TIM_IC_Init(&g_tim_handle); 
	
	TIM_IC_InitTypeDef  tim_channel_set;
	tim_channel_set.ICFilter=0;
	tim_channel_set.ICPolarity=TIM_ICPOLARITY_RISING;
	tim_channel_set.ICPrescaler=TIM_ICPSC_DIV1;
	tim_channel_set.ICSelection=TIM_ICSELECTION_DIRECTTI;
	
	HAL_TIM_IC_ConfigChannel (&g_tim_handle ,&tim_channel_set ,TIM_CHANNEL_1);
	
	
	HAL_NVIC_EnableIRQ(TIM1_UP_TIM10_IRQn); 
	HAL_NVIC_SetPriority (TIM1_UP_TIM10_IRQn ,2,2);
	
	HAL_NVIC_EnableIRQ(TIM1_CC_IRQn); 
	HAL_NVIC_SetPriority (TIM1_CC_IRQn ,2,3);
	
	__HAL_TIM_ENABLE_IT(&g_tim_handle ,TIM_IT_UPDATE );
	
	
	
	HAL_TIM_IC_Start_IT(&g_tim_handle ,TIM_CHANNEL_1);
	

}


void HAL_TIM_IC_MspInit(TIM_HandleTypeDef *htim)
{
  __HAL_RCC_GPIOA_CLK_ENABLE();
	GPIO_InitTypeDef gpio_init_struct;
	gpio_init_struct.Alternate=GPIO_AF1_TIM1;
	gpio_init_struct.Mode=MODE_AF;
	gpio_init_struct.Pin=GPIO_PIN_8;
	gpio_init_struct.Pull=GPIO_PULLUP;
	gpio_init_struct.Speed=GPIO_SPEED_FREQ_HIGH;
	
	HAL_GPIO_Init(GPIOA ,&gpio_init_struct);
	

}



void TIM1_UP_TIM10_IRQHandler(void)/*定时器更新中断函数*/
{
  HAL_TIM_IRQHandler(&g_tim_handle ); 
}

//void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)/*定时器更新中断回调函数*/
//{
//    if(htim->Instance ==TIM1)
//	{
//			if(g_capture_sta & 0x40)/*捕获上升沿之后定时器更新次数才会增加*/
//			{
//				g_period_num++;
//		
//			}            /*此处代码移植到btim.c中以防止函数重定义报错*/
//    }
//}


void TIM1_CC_IRQHandler(void)/*捕获中断处理函数*/
{
  HAL_TIM_IRQHandler(&g_tim_handle );
	
	
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)/*捕获中断处理回调函数*/
{

	if(g_capture_sta & 0x40)/*说明之前接收到了上升沿*/
	{  
		__HAL_TIM_SET_CAPTUREPOLARITY(&g_tim_handle, TIM_CHANNEL_1, TIM_INPUTCHANNELPOLARITY_RISING);    /*  设置为上升沿捕获 */
		capture_time=HAL_TIM_ReadCapturedValue(&g_tim_handle, TIM_CHANNEL_1);         /* 读取CCR1也可以清CC1IF标志位 */
		capture_time=capture_time+(g_period_num*10000);
		g_capture_sta &=(~0x40);                          /*清零上升沿捕获位*/
										
	}
	else
	{
        __HAL_TIM_SET_COUNTER(&g_tim_handle, 0);       /* 清空定时器值 */
        __HAL_TIM_SET_CAPTUREPOLARITY(&g_tim_handle, TIM_CHANNEL_1, TIM_INPUTCHANNELPOLARITY_FALLING);    /*  设置为下降沿捕获 */
		g_period_num=0;                     						/*清零定时器溢出次数*/
		capture_time=0;
		g_capture_sta |=0x40;                          /*标记上升沿捕获位*/
									
	}
									
	if(capture_time>3500 && capture_time<5500)/*说明收到了引导码（起始码）*/
	{
		g_capture_sta |=0x80;/*标记获取了起始码*/
									
	}
									
	if(g_capture_sta &0x80)          /*判断是否接收到了起始码，为真则已接收到起始码*/
	{
										
		if((g_capture_sta & 0x3F)<32)/*接收数据位小于32个*/	
		{	
    		if(capture_time>1400 && capture_time<2000)/*说明获得了高电平*/
			{
				g_capture_data=g_capture_data>>1;
				g_capture_data |=0x80000000;/*最高位写1*/
				g_capture_sta++;            /*接收到的数据加1位*/
			}
			else if(capture_time>400 && capture_time<1000)  /*说明获得了低电平*/
			{
				g_capture_data=g_capture_data>>1;           /*最高位补零*/
				g_capture_sta++;                            /*接收到的数据加1位*/
												
			}
	   }		
	}

				
}




