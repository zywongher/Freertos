
#include "./BSP/RTC/rtc.h"

RTC_HandleTypeDef g_my_rtc_handle;
uint8_t const table_week[12] = {0, 3, 3, 6, 1, 4, 6, 2, 5, 0, 3, 5};

void rtc_write_bkr(uint32_t bkrx, uint32_t data)
{
    HAL_PWR_EnableBkUpAccess();     /* 取消备份区写保护 */
    HAL_RTCEx_BKUPWrite(&g_my_rtc_handle, bkrx, data);
}

 uint32_t rtc_read_bkr(uint32_t bkrx)
{
    uint32_t temp = 0;
    temp = HAL_RTCEx_BKUPRead(&g_my_rtc_handle, bkrx);
    return temp; /* 返回读取到的值 */
}




HAL_StatusTypeDef my_rtc_settime(uint8_t hours , uint8_t minutes ,uint8_t seconds ,uint8_t am_pm_format)
{
	RTC_TimeTypeDef my_settime_struct;
	my_settime_struct.Hours=hours;
	my_settime_struct.Minutes=minutes;
	my_settime_struct.Seconds=seconds;
	my_settime_struct.TimeFormat=am_pm_format;/*设置ampm格式*/
	my_settime_struct.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
  my_settime_struct.StoreOperation = RTC_STOREOPERATION_RESET;

	 
	
			return 	HAL_RTC_SetTime( &g_my_rtc_handle,&my_settime_struct, RTC_FORMAT_BIN) ;

		
	

}

HAL_StatusTypeDef my_rtc_setdate(uint8_t years,uint8_t months,uint8_t weeks,uint8_t days)
{
	RTC_DateTypeDef my_rtc_setdate_struct;
	
	my_rtc_setdate_struct.Year=years;
	my_rtc_setdate_struct.Month=months;
	my_rtc_setdate_struct.WeekDay=weeks;
	my_rtc_setdate_struct.Date=days;
	
		return 	HAL_RTC_SetDate( &g_my_rtc_handle,&my_rtc_setdate_struct, RTC_FORMAT_BIN) ;

		
	

	
	
}



 void my_rtc_gettime(uint8_t *hour, uint8_t *min, uint8_t *sec, uint8_t *ampm)
{
	RTC_TimeTypeDef my_gettime_struct;
	HAL_RTC_GetTime( &g_my_rtc_handle,&my_gettime_struct, RTC_FORMAT_BIN);
	*hour=my_gettime_struct.Hours;
	*min=my_gettime_struct.Minutes;
	*sec=my_gettime_struct.Seconds;
	*ampm=my_gettime_struct.TimeFormat;/*设置ampm格式*/
	
}

void my_rtc_getdate(uint8_t *year, uint8_t *month, uint8_t *date, uint8_t *week)
{
	RTC_DateTypeDef my_rtc_getdate_struct;
	HAL_RTC_GetDate( &g_my_rtc_handle,&my_rtc_getdate_struct, RTC_FORMAT_BIN);/*错把HAL_RTC_GetDate写成HAL_RTC_SetDate导致读取时间后没读取日期从而令RTC停止工作问题排查了3天*/
	
	*year=my_rtc_getdate_struct.Year;
	*month=my_rtc_getdate_struct.Month;
	*date=my_rtc_getdate_struct.Date;
	*week=my_rtc_getdate_struct.WeekDay;

}








uint8_t my_rtc_init(void)	
{
	
	uint16_t bkpflag = 0;
	
	    __HAL_RCC_RTC_ENABLE();     /* RTC使能 */
    HAL_PWR_EnableBkUpAccess(); /* 取消备份区域写保护 */
    __HAL_RCC_PWR_CLK_ENABLE(); /* 使能电源时钟PWR */
	
	g_my_rtc_handle.Instance=RTC;
	g_my_rtc_handle.Init.HourFormat=RTC_HOURFORMAT_24;
	g_my_rtc_handle.Init.AsynchPrediv=0x7F;
	g_my_rtc_handle.Init.SynchPrediv=0xFF;
	g_my_rtc_handle.Init.OutPut=RTC_OUTPUT_DISABLE;
	g_my_rtc_handle.Init.OutPutPolarity=RTC_OUTPUT_POLARITY_HIGH;
	g_my_rtc_handle.Init.OutPutType=RTC_OUTPUT_TYPE_OPENDRAIN;
	
	
   /* 检查是不是第一次配置时钟 */
    bkpflag = rtc_read_bkr(0);                /* 读取BKP0的值 */

    if (HAL_RTC_Init(&g_my_rtc_handle) != HAL_OK)
    {		
        return 1;
    }

 if ((bkpflag != 0x5050) && (bkpflag != 0x5051))     /* 之前未初始化过, 重新配置 */
  {

				my_rtc_setdate(25, 11, 6, 8);                     /* 设置日期 */
       	my_rtc_settime(19, 32, 33, RTC_HOURFORMAT12_AM);   /* 设置时间, 根据实际时间修改 */
	}
    return 0;

}





void HAL_RTC_MspInit(RTC_HandleTypeDef* hrtc)
{
	
		uint16_t retry = 200;
	
	RCC_OscInitTypeDef my_oscconfig;
	RCC_PeriphCLKInitTypeDef my_PeriphCLKConfig;
	
	__HAL_RCC_RTC_ENABLE();
	__HAL_RCC_PWR_CLK_ENABLE();
	HAL_PWR_EnableBkUpAccess();/*取消备份域写保护*/
	__HAL_RCC_RTC_ENABLE();


		/* 使用寄存器的方式去检测LSE是否可以正常工作 */
   RCC->BDCR |= 1 << 0;        /* 尝试开启LSE */
	
	    while (retry && ((RCC->BDCR & 0x02) == 0))  /* 等待LSE准备好 */
    {
        retry--;
        delay_ms(5);
    }
	
	    if (retry == 0)     /* LSE起振失败 使用LSI */
    {
				
				printf("进入LSI设置\r\n");
			  my_oscconfig.OscillatorType = RCC_OSCILLATORTYPE_LSI;  /* 选择要配置的振荡器 */
        my_oscconfig.LSIState = RCC_LSI_ON;                    /* LSI状态：开启 */
        my_oscconfig.PLL.PLLState = RCC_PLL_NONE;              /* PLL无配置 */
        HAL_RCC_OscConfig(&my_oscconfig);                      /* 配置设置的rcc_oscinitstruct */

        my_PeriphCLKConfig.PeriphClockSelection = RCC_PERIPHCLK_RTC; /* 选择要配置外设 RTC */
        my_PeriphCLKConfig.RTCClockSelection = RCC_RTCCLKSOURCE_LSI; /* RTC时钟源选择LSI */
        HAL_RCCEx_PeriphCLKConfig(&my_PeriphCLKConfig);             /* 配置设置的rcc_periphclkinitstruct */
			
        rtc_write_bkr(0, 0x5051);
			
    }
    else
    {
			
			
        my_oscconfig.OscillatorType = RCC_OSCILLATORTYPE_LSE;        /* 选择要配置的振荡器 */
        my_oscconfig.LSEState = RCC_LSE_ON;                          /* LSE状态:开启 */
			  my_oscconfig.PLL.PLLState = RCC_PLL_NONE;                    /* PLL不配置 */
        HAL_RCC_OscConfig(&my_oscconfig) ;			                		/* 配置设置的rcc_oscinitstruct */
			

        my_PeriphCLKConfig.PeriphClockSelection = RCC_PERIPHCLK_RTC; /* 选择要配置外设RTC */
        my_PeriphCLKConfig.RTCClockSelection = RCC_RTCCLKSOURCE_LSE; /* RTC时钟源选择LSE */
        HAL_RCCEx_PeriphCLKConfig(&my_PeriphCLKConfig) ;            /* 配置设置的rcc_periphclkinitstruct */
			
        rtc_write_bkr(0, 0x5050);

    }
		


}

uint8_t rtc_get_week(uint16_t year, uint8_t month, uint8_t day)
{
    uint16_t temp;
    uint8_t yearH, yearL;

    yearH = year / 100;
    yearL = year % 100;

    /*  如果为21世纪,年份数加100 */
    if (yearH > 19)
    {
        yearL += 100;
    }

    /*  所过闰年数只算1900年之后的 */
    temp = yearL + yearL / 4;
    temp = temp % 7;
    temp = temp + day + table_week[month - 1];

    if (yearL % 4 == 0 && month < 3)
    {
        temp--;
    }

    temp %= 7;

    if (temp == 0)
    {
        temp = 7;
    }

    return temp;
}



void rtc_set_alarma(uint8_t week, uint8_t hour, uint8_t min, uint8_t sec)
{
    RTC_AlarmTypeDef rtc_alarm_handle;
    
    rtc_alarm_handle.AlarmTime.Hours = hour;                                /* 小时 */
    rtc_alarm_handle.AlarmTime.Minutes = min;                               /* 分钟 */
    rtc_alarm_handle.AlarmTime.Seconds = sec;                               /* 秒 */
    rtc_alarm_handle.AlarmTime.SubSeconds = 0;
    rtc_alarm_handle.AlarmTime.TimeFormat = RTC_HOURFORMAT12_AM;
    
    rtc_alarm_handle.AlarmMask = RTC_ALARMMASK_NONE;                        /* 精确匹配星期, 时分秒 */
    rtc_alarm_handle.AlarmSubSecondMask = RTC_ALARMSUBSECONDMASK_NONE;
    rtc_alarm_handle.AlarmDateWeekDaySel = RTC_ALARMDATEWEEKDAYSEL_WEEKDAY; /* 按星期 */
    rtc_alarm_handle.AlarmDateWeekDay = week;                               /* 星期 */
    rtc_alarm_handle.Alarm = RTC_ALARM_A;                                   /* 闹钟A */
    HAL_RTC_SetAlarm_IT(&g_my_rtc_handle, &rtc_alarm_handle, RTC_FORMAT_BIN);
    
    HAL_NVIC_SetPriority(RTC_Alarm_IRQn, 1, 2);   /* 抢占优先级1,子优先级2 */
    HAL_NVIC_EnableIRQ(RTC_Alarm_IRQn);
}

/**
 * @breif       周期性唤醒定时器设置
 * @param       wksel
 *   @arg       RTC_WAKEUPCLOCK_RTCCLK_DIV16        ((uint32_t)0x00000000)
 *   @arg       RTC_WAKEUPCLOCK_RTCCLK_DIV8         ((uint32_t)0x00000001)
 *   @arg       RTC_WAKEUPCLOCK_RTCCLK_DIV4         ((uint32_t)0x00000002)
 *   @arg       RTC_WAKEUPCLOCK_RTCCLK_DIV2         ((uint32_t)0x00000003)
 *   @arg       RTC_WAKEUPCLOCK_CK_SPRE_16BITS      ((uint32_t)0x00000004)
 *   @arg       RTC_WAKEUPCLOCK_CK_SPRE_17BITS      ((uint32_t)0x00000006)
 * @note        000,RTC/16;001,RTC/8;010,RTC/4;011,RTC/2;
 * @note        注意:RTC就是RTC的时钟频率,即RTCCLK!
 * @param       cnt: 自动重装载值.减到0,产生中断.
 * @retval      无
 */
void rtc_set_wakeup(uint8_t wksel, uint16_t cnt)
{ 
    __HAL_RTC_WAKEUPTIMER_CLEAR_FLAG(&g_my_rtc_handle, RTC_FLAG_WUTF);  /* 清除RTC WAKE UP的标志 */

    HAL_RTCEx_SetWakeUpTimer_IT(&g_my_rtc_handle, cnt, wksel);          /* 设置重装载值和时钟 */

    HAL_NVIC_SetPriority(RTC_WKUP_IRQn, 2, 2);                       /* 抢占优先级2, 子优先级2 */
    HAL_NVIC_EnableIRQ(RTC_WKUP_IRQn);
}

/**
 * @breif       RTC闹钟中断服务函数
 * @param       无
 * @retval      无
 */
void RTC_Alarm_IRQHandler(void)
{
    HAL_RTC_AlarmIRQHandler(&g_my_rtc_handle);
}

/**
 * @breif       RTC闹钟A中断处理回调函数
 * @param       hrtc : RTC句柄
 * @retval      无
 */
void HAL_RTC_AlarmAEventCallback(RTC_HandleTypeDef *hrtc)
{
    printf("ALARM A!\r\n");
}

/**
 * @breif       RTC WAKE UP中断服务函数
 * @param       无
 * @retval      无
 */
void RTC_WKUP_IRQHandler(void)
{
    HAL_RTCEx_WakeUpTimerIRQHandler(&g_my_rtc_handle); 
}

/**
 * @breif       RTC WAKE UP中断处理处理回调函数
 * @param       hrtc : RTC句柄
 * @retval      无
 */
void HAL_RTCEx_WakeUpTimerEventCallback(RTC_HandleTypeDef *hrtc)
{
    LED1_TOGGLE();
}




//void setclr(uint8_t set_clr)
//{
//	 changeclr=set_clr;
//}




//			dengdai=600;
//			 while((RTC->ISR &1<<4)==0 && dengdai )/*等待日历初始化成功*/
//			{
//				dengdai--;
//				
//			} 
//			 if(dengdai==0)
//			 {
//				printf("日历初始化失败\r\n");
//			 }
//			 else
//			 {
//				
//				printf("日历初始化成功\r\n");
//			 
//			 }
//			 
//			 	__HAL_RCC_PWR_CLK_ENABLE();
//			HAL_PWR_EnableBkUpAccess();/*取消备份域写保护*/
//			 RTC->ISR=(1<<7); /*进入初始化模式*/
//			 	dengdai=600;
//			 while((RTC->ISR &1<<4)==0 && dengdai )/*等待日历初始化成功*/
//			{
//				dengdai--;
//				
//			} 
//			 	RTC->ISR |=(1<<6);/*"允许硬件自动更新日历定时器，开始手动设置"加入此语句后日期设置成功，电压不稳可能导致时间和日期初始化失败*/

//			 
//			dengdai=60000;
//			 while((RTC->ISR &1<<6)==0 && dengdai )/*等待允许硬件自动更新日历定时器*/
//			{
//				dengdai--;
//				
//			} 
//			
//						 if(dengdai==0)
//			 {
//				printf("初始化函数结尾硬件自动更新日历定时器失败\r\n");
//			 }
//			 else
//			 {
//				
//				printf("初始化函数结尾已允许硬件自动更新日历定时器\r\n");
//			 
//			 }

			 

