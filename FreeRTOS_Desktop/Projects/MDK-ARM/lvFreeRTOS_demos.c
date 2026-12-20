#include "lvFreeRTOS_demos.h"
#include "my_gui.h"   /*该头文件放置在"lvFreeRTOS_demos.h"导致函数desk_generate(),报警告：未显式声明;放置此处时函数desk_generate();警告消除*/
#include "./WAV_PLAYER/wav_player.h"

/*task_start任务*/
#define TASK_START_STACK_DEPT 256
#define TASK_START_PRI  2
TaskHandle_t task_start_handle;
void task_start(void);

/*task1任务(LVGL刷新任务)*/
#define TASK1_STACK_DEPT 1512
#define TASK1_PRI  6
TaskHandle_t task1_handle;
void task1(void*pvParameter);

/*task2任务（LDE灯闪烁任务，指示程序正常运行）*/
#define TASK2_STACK_DEPT 256
#define TASK2_PRI  4
TaskHandle_t task2_handle;
void task2(void*pvParameter);

/*task3任务（文件管理任务）*/
#define TASK3_STACK_DEPT     1024
#define TASK3_PRI  5           /*当任务优先级低于LVGL刷新任务时会导致汉字与对象绘制混乱*/
TaskHandle_t task3_handle;
void task3(void*pvParameter);

/*task_beep任务,蜂鸣器音效任务*/
#define TASK_BEEP_STACK_DEPT     128
#define TASK_BEEP_PRI  7           
TaskHandle_t task_beep_handle;
void task_beep(void*pvParameter);
uint8_t music_notify=0;

/*task_music任务，音乐播放器任务*/
#define TASK_MUSIC_STACK_DEPT     512
#define TASK_MUSIC_PRI  8           
TaskHandle_t task_music_handle;
void task_music(void*pvParameter);
uint8_t enter__music_player=0;
void music_set_info_lb(__wavctrl wav_struct);/*在音乐播放器面板中显示音频信息*/
void music_set_current_time(music_operate_str wav_struct1 ,__wavctrl  wav_struct2);/*设置当前音乐已播放时间，同时设置进度条的值*/

/*task_EM任务，环境监测任务*/
#define TASK_EM_STACK_DEPT     512
#define TASK_EM_PRI  5           
TaskHandle_t task_EM_handle;
void task_EM(void*pvParameter);
extern EM_operate_t EM_operate_struct;/*该文件在my_gui.c中被定义*/

uint32_t notify_value;
SemaphoreHandle_t semphr_file_management_create;     /*文件管理系统创建信号量*/
SemaphoreHandle_t semphr_TFfile_management_create;   /*文件管理系统创建信号量*/
SemaphoreHandle_t semphr_anyfile_management_create;  /*文件管理系统创建信号量*/
SemaphoreHandle_t semphr_anyfile_management_back;    /*文件管理系统创建信号量*/
SemaphoreHandle_t file_management_mutex;             /*文件管理互斥锁*/
QueueHandle_t   file_management_queue;               /*创建文件管理队列*/
extern file_management_t* file_management_struct;
SemaphoreHandle_t music_dma_semphr_one;/**/
SemaphoreHandle_t music_dma_semphr_two;/**/

void lv_FreeRTOS_demos(void)
{
  xTaskCreate( (TaskFunction_t) task_start,
                            ( char * )"task_start", /*lint !e971 Unqualified char types are allowed for strings and single characters only. */
                            (configSTACK_DEPTH_TYPE) TASK_START_STACK_DEPT,
                            NULL,
                            (UBaseType_t) TASK_START_PRI,
                            (TaskHandle_t * ) &task_start_handle );

    vTaskStartScheduler();

}


void task_start(void)
{
  taskENTER_CRITICAL();/*进入临界区*/
    
    semphr_file_management_create=xSemaphoreCreateBinary();    
    semphr_TFfile_management_create=xSemaphoreCreateBinary();   /*此信号量没创建导致程序卡死*/
    semphr_anyfile_management_create=xSemaphoreCreateBinary();   /*此信号量没创建导致程序卡死*/
    semphr_anyfile_management_back=xSemaphoreCreateBinary();   /*此信号量没创建导致程序卡死*/    
    file_management_mutex=xSemaphoreCreateMutex();              /*创建互斥信号量*/
    //file_management_queue=xQueueCreate(1,sizeof(file_management_t));        /*创建队列*/
//    music_dma_semphr_one=xSemaphoreCreateBinary();   /*音乐播放器*/  
//    music_dma_semphr_two=xSemaphoreCreateBinary();   /*音乐播放器*/ 
    
    xTaskCreate( (TaskFunction_t) task1,
                ( char * )"task1", 
                (configSTACK_DEPTH_TYPE) TASK1_STACK_DEPT,
                  NULL,
                (UBaseType_t) TASK1_PRI,
                (TaskHandle_t * ) &task1_handle );

    xTaskCreate( (TaskFunction_t) task2,
                ( char * )"task2", 
                (configSTACK_DEPTH_TYPE) TASK2_STACK_DEPT,
                  NULL,
                (UBaseType_t) TASK2_PRI,
                (TaskHandle_t * ) &task2_handle );
                
    xTaskCreate( (TaskFunction_t) task3,
                ( char * )"task3", 
                (configSTACK_DEPTH_TYPE) TASK3_STACK_DEPT,
                  NULL,
                (UBaseType_t) TASK3_PRI,
                (TaskHandle_t * ) &task3_handle );       

    xTaskCreate( (TaskFunction_t) task_beep,
                ( char * )"task_beep", 
                (configSTACK_DEPTH_TYPE) TASK_BEEP_STACK_DEPT,
                  NULL,
                (UBaseType_t) TASK_BEEP_PRI,
                (TaskHandle_t * ) &task_beep_handle );  

    xTaskCreate( (TaskFunction_t) task_music,
                ( char * )"task_music", 
                (configSTACK_DEPTH_TYPE) TASK_MUSIC_STACK_DEPT,
                  NULL,
                (UBaseType_t) TASK_MUSIC_PRI,
                (TaskHandle_t * ) &task_music_handle );     

                xTaskCreate( (TaskFunction_t) task_EM,             /*总栈深不足导致任务创建失败*/
                ( char * )"task_EM", 
                (configSTACK_DEPTH_TYPE) TASK_EM_STACK_DEPT,
                  NULL,
                (UBaseType_t) TASK_EM_PRI,
                (TaskHandle_t * ) &task_EM_handle );                   
    
    vTaskDelete(task_start_handle);
    taskEXIT_CRITICAL();/*退出临界区*/
}


/*存放LVGL屏幕刷新代码*/
void task1(void*pvParameter)
{
    desk_generate();
    uint32_t stack_water;
    uint16_t i=0;
    while (1)
    {
        if(enter__music_player)
        {
            i++;/*当已进入音乐播放器时才允许自加*/
        }
        
        
        xSemaphoreTake(file_management_mutex,portMAX_DELAY);    /*获取资源锁*/
        if((i==40)&&enter__music_player) /*当前已进入音乐播放*/ /*原代码为i==100导致退出音乐播放器后仍然在写已被删除的歌曲信息及进度条对象（导致程序卡死）*/
        {
            music_set_current_time( music_opera_struct,g_wav_info_struct);/*约0.5秒刷新一次歌曲信息及进度条*/
            i=0;
        }
        
        lv_timer_handler();
        xSemaphoreGive(file_management_mutex);                  /*释放资源锁*/
        vTaskDelay(5);
        
//     stack_water=uxTaskGetStackHighWaterMark(task1_handle);
//        if(i==1000)
//        {
//            printf("lvgl_history_stack_level:%d\r\n",stack_water);    /*检测历史栈深剩余*/
//            i=0;
//        }
//        
    }

}

/*存放LED闪烁代码，指示系统正常运行*/
void task2(void*pvParameter)
{
  while(1)
    {
        LED0(0);
        LED1(1);
        vTaskDelay(1000);
        LED0(1);
        LED1(0);
        vTaskDelay(1000);
    }

}

/*文件管理任务*/
void task3(void*pvParameter)
{   
    BaseType_t res;
    
    while(1)
    {   

               xSemaphoreTake(file_management_mutex,portMAX_DELAY);  /*获取资源锁*/
                
              if(xSemaphoreTake(semphr_file_management_create,0))
              {
                        file_list_flush((uint8_t*)"0:");      /*刷新列表*/
              }
              
              /*当延迟设为1时，同时此信号量semphr_TFfile_management_create又没创建导致程序卡死*/
              if(xSemaphoreTake(semphr_TFfile_management_create,0))
              {
                        file_list_flush((uint8_t*)"1:");      /*刷新列表*/
              }
               /*当延迟设为1时，同时此信号量semphr_TFfile_management_create又没创建导致程序卡死*/
              if(xSemaphoreTake(semphr_anyfile_management_create,0) )
              {
                        file_list_flush((uint8_t*)file_management_struct->dir_path);      /*刷新列表*/
              }
               /*当延迟设为1时，同时此信号量semphr_TFfile_management_create又没创建导致程序卡死*/
              if(xSemaphoreTake(semphr_anyfile_management_back,0) )
              {
                        file_list_flush((uint8_t*)file_management_struct->dir_path);      /*刷新列表*/
              }
              xSemaphoreGive(file_management_mutex);    /*释放资源锁*/
                 vTaskDelay(5);
    }
}    

/*按键蜂鸣器音效任务*/
void task_beep(void*pvParameter)
{
    while(1)
    {
        BEEP(1);    /*开启蜂鸣器*/
        vTaskDelay(50);
        BEEP(0);    /*关闭蜂鸣器*/
        vTaskSuspend(NULL);    /*挂起任务*/
    }
}

void task_music(void*pvParameter)
{
    uint32_t notify_val=0;
    while(1)
    {
        
        if(enter__music_player)/*已进入音乐播放器且当前歌曲音乐数据为未播完*/
        {
           xSemaphoreTake(file_management_mutex,portMAX_DELAY);  /*获取资源锁*/
            if(enter__music_player==0)
            {
                music_notify=0;/*防止已标记挂起任务的情况下依然执行后续内存、文件操作*/
                music_opera_struct.buf_cge_num=0; /*防止已标记挂起任务的情况下依然执行后续内存、文件操作*/
            }
            
            if((music_opera_struct.buf_changed_num==music_opera_struct.buf_cge_num)&&(music_opera_struct.buf_cge_num!=0))/*如果播放缓冲区次数达到上限，则停止或重新播放*/
            {
                if(music_opera_struct.music_mode==0)/*当前为单曲循环模式*/
                {
                    
                    music_opera_struct.music_read_file=1; /*标记在读音频文件*/
                    wav_paly_again();/*重新播放*/
                    music_opera_struct.music_read_file=0; /*标记未读音频文件*/
                    
                }
                else if(music_opera_struct.music_mode==1)/*当前为全局播放模式*/
                {
                    
                    music_opera_struct.music_read_file=1; /*标记在读音频文件*/
                    mylv_music_play_circular();
                    music_opera_struct.music_read_file=0; /*标记未读音频文件*/
                    
                }
                
            }            
               
               if((music_notify==1)&&(music_opera_struct.buf_changed_num<music_opera_struct.buf_cge_num) )
                {
                        music_opera_struct.music_read_file=1; /*标记在读音频文件*/
                        change_buf_for_TF(1 );/*切换缓存*/
                        music_notify=0;
                        music_opera_struct.music_read_file=0; /*标记未读音频文件*/
                }
                else if((music_notify==2)&&(music_opera_struct.buf_changed_num<music_opera_struct.buf_cge_num))
                {
                        music_opera_struct.music_read_file=1; /*标记在读音频文件*/
                        change_buf_for_TF(2 );/*切换缓存*/
                        music_notify=0;
                        music_opera_struct.music_read_file=0; /*标记未读音频文件*/
                }
   
            notify_val=ulTaskNotifyTake(pdTRUE,0);  /*接收到通知值后清零，等待时间为0*/
            if(enter__music_player==0)
            {
                notify_val=0;/*防止已标记挂起任务的情况下依然执行后续内存、文件操作*/
            }                
            if(notify_val)
            {
                wav_play();
            }
             
            xSemaphoreGive(file_management_mutex);    /*释放资源锁*/
        }
        else if(enter__music_player==0)
        {
            vTaskSuspend(NULL);    /*挂起任务*/
        }
        vTaskDelay(10);

    }    

}

void task_EM(void*pvParameter)
{
    while(1)
    {
        if(EM_operate_struct.EM_task_on)
        {
            taskENTER_CRITICAL();    /*进入临界区*/
                EM_temperature_for_RTOS(); /*温度采集*/
                EM_light_for_RTOS();/*光强度采集*/
                EM_compass_for_RTOS();/*磁场（指南针）信号采集*/
            taskEXIT_CRITICAL();     /*退出临界区*/
            vTaskDelay(100);/*延迟100ms*/
        }
        else
        {
            vTaskSuspend(NULL);    /*挂起任务*/
        
        }
    
    }

}




