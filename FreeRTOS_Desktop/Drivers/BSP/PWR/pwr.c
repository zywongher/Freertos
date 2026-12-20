#include "./BSP/PWR/pwr.h"


extern TIM_HandleTypeDef g_timx_handle;         /* 定时器参数句柄TIM6,定义在btim.c*/
extern TIM_HandleTypeDef g_tim_handle;          /* 定时器参数句柄TIM1,定义在tim_redet.c红外遥控*/
void my_goto_sleepmode(void)/*进入睡眠模式*/
{
	//printf("开始进入睡眠模式");
//	__HAL_RCC_PWR_CLK_ENABLE();
//    printf("NVIC->ISER[0]:%d\r\n",NVIC->ISER[0]);
//    printf("NVIC->ISER[1]:%d\r\n",NVIC->ISER[1]);
    HAL_TIM_Base_Stop_IT(&g_timx_handle); /*关闭时基定时器TIM6的更新中断*/
    __HAL_TIM_DISABLE_IT(&g_tim_handle,TIM_IT_CC1|TIM_IT_CC2|TIM_IT_UPDATE);  /*失能红外遥控器中断*/
    __HAL_TIM_CLEAR_IT(&g_tim_handle,TIM_IT_CC1|TIM_IT_CC2|TIM_IT_UPDATE);    /*清除红外遥控器中断标志位*/
    __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_0);
    NVIC_ClearPendingIRQ(EXTI0_IRQn);
    __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_0);
		HAL_SuspendTick();
//    __HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU); /*清除所有中断标志*/
	HAL_PWR_EnterSLEEPMode(PWR_MAINREGULATOR_ON, PWR_SLEEPENTRY_WFI);
    HAL_ResumeTick();
    __HAL_TIM_DISABLE_IT(&g_tim_handle,TIM_IT_CC1|TIM_IT_CC2|TIM_IT_UPDATE);/*使能红外遥控器中断*/
    HAL_TIM_Base_Start_IT(&g_timx_handle);                       /* 使能定时器x和定时器更新中断 */
	
	
}


void my_goto_stopmode(void)/*进入停止模式*/
{
	//printf("开始进入停止模式");
	__HAL_RCC_PWR_CLK_ENABLE();
	HAL_SuspendTick();
    __HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU);   /*清除所有中断标志*/
	HAL_PWR_EnterSTOPMode(PWR_LOWPOWERREGULATOR_ON,PWR_STOPENTRY_WFI);
}


void my_goto_standbymode(void)/*进入待机模式*/
{
  //printf("开始进入待机模式");
	__HAL_RCC_AHB1_FORCE_RESET();
	
	__HAL_RCC_PWR_CLK_ENABLE();
	__HAL_RCC_BACKUPRESET_FORCE();
	HAL_PWR_EnableBkUpAccess();
	
	__HAL_RTC_WRITEPROTECTION_DISABLE(&g_my_rtc_handle);
	
	__HAL_PWR_CLEAR_FLAG(PWR_FLAG_SB);
	
	__HAL_RTC_ALARM_DISABLE_IT(&g_my_rtc_handle ,RTC_IT_ALRA|RTC_IT_ALRB);
	__HAL_RTC_WAKEUPTIMER_DISABLE_IT(&g_my_rtc_handle ,RTC_IT_WUT);
	__HAL_RTC_TIMESTAMP_DISABLE_IT(&g_my_rtc_handle ,RTC_IT_TS);
	
	
	__HAL_RTC_ALARM_CLEAR_FLAG(&g_my_rtc_handle ,RTC_FLAG_ALRAF|RTC_FLAG_ALRBF);
	__HAL_RTC_WAKEUPTIMER_CLEAR_FLAG(&g_my_rtc_handle ,RTC_FLAG_WUTF);
	__HAL_RTC_TIMESTAMP_CLEAR_FLAG(&g_my_rtc_handle ,RTC_FLAG_TSF);	
	
	
	__HAL_RCC_BACKUPRESET_RELEASE();
	__HAL_RTC_WRITEPROTECTION_ENABLE(&g_my_rtc_handle);
	__HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU);  /*清除所有中断标志*/
	
	HAL_PWR_EnableWakeUpPin(PWR_WAKEUP_PIN1);
	
	HAL_PWR_EnterSTANDBYMode();
	
	
	
}





void my_wakeup_init(void)/*唤醒引脚PA0初始化*/
{
	GPIO_InitTypeDef my_wakeup_struct;
	
	__HAL_RCC_GPIOA_CLK_ENABLE();
	
	my_wakeup_struct.Pin=GPIO_PIN_0;
	my_wakeup_struct.Mode=GPIO_MODE_IT_RISING;
	my_wakeup_struct.Pull=GPIO_PULLDOWN;
	my_wakeup_struct.Speed=GPIO_SPEED_FREQ_HIGH;
	
	
	HAL_GPIO_Init(GPIOA ,&my_wakeup_struct);
	
	HAL_NVIC_SetPriority(EXTI0_IRQn ,2,2);
	HAL_NVIC_EnableIRQ(EXTI0_IRQn);
	
}


void  EXTI0_IRQHandler(void)
{
	HAL_GPIO_EXTI_IRQHandler( GPIO_PIN_0);
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	LED1(0);/*让绿色LED亮起*/
}














