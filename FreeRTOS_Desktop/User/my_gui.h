#ifndef _MY_GUI_H
#define _MY_GUI_H
#include "stdbool.h"
#include "lvgl.h"
#include "stdio.h"
#include "./BSP/BEEP/beep.h"
#include "./WAV_PLAYER/wav_player.h"

typedef struct
{
    char current_dir_path[1024];          /*当前目录路径名*/
    char current_filename_buf[40][128];   /*当前目录下文件名缓存，最多存储40个文件名*/
    char file_path_for_open[1024];        /*待打开文件的绝对路径*/
    uint8_t file_num;                     /*当前文件夹文件名数量*/
    uint8_t current_play_file_num;        /*当前正在播放的文件序号*/
    uint8_t current_picture_type;         /*当前显示图片类型：0为无图片显示,1为gif,2为bmp,png,jpg*/
    uint8_t filelist_and_play_open;        /*为1时文件列表已打开、为2时播放模式已打开*/
}current_dirandfilename_t;

typedef struct
{
    char dir_buf[10][128];         /*目录缓存，支持10层目录,每层目录最32个汉字*/
    char dir_path[1024];           /*绝对目录路径*/
    uint8_t dir_layer;             /*目录层次:0层为桌面，1层为各磁盘预览，2层为任意磁盘根目录，以此类推*/
    uint8_t app;                   /*当前打开文件浏览器的应用编号*/
                                           /*app=1当前打开文件浏览器的应用是文件浏览器*/
                                           /*app=2当前打开文件浏览器的应用是文本阅读器*/
                                           /*app=3当前打开文件浏览器的应用是图片播放器*/
                                           /*app=4当前打开文件浏览器的应用是音乐播放*/
                                           /*app=5当前打开文件浏览器的应用是视频播放*/
}file_management_t;

typedef enum
{
    bmp,
    png,
    jpg,
    sjpg,
    gif,
    wav,
    mp3,
    avi,
    mp4,
    txt,
    c,          /*.C文件*/
    h,          /*.H文件*/
    s,          /*.S文件*/
    file_default
}fileextension_t;       /*文件后缀名枚举类型*/

#define set_bit(variable,bit)        variable|=1<<bit           /*对某位置1*/
#define clear_bit(variable,bit)      variable &=~(1<<bit)       /*对某位置0*/

#define  MUSIC_PATH_DEFUALT "1:/MUSIC"   /*音乐文件默认路径*/

typedef  struct
{
    char current_filename_buf[40][128];   /*当前目录下文件名缓存，最多存储40个文件名*/
    char file_path_for_open[1024];        /*待打开文件的绝对路径*/
    uint8_t file_num;                     /*当前文件夹文件名数量*/
    uint8_t current_play_file_num;        /*当前正在播放的文件序号*/
    uint8_t filelist_play;                /*为1时文件列表已打开、为0时未打开*/ 
    
    
}music_filename_buf_operate;

typedef  struct
{
    uint8_t EM_task_on;             /*如果打开了环境监测RTOS任务开关*/
    uint8_t temperature_start_on;   /*温度启动状态*/
    uint8_t temperature_wifi_on;    /*温度WiFi传输启动状态*/
    short  temperature_max;      /*温度历史最大值*/
    short  temperature_min;      /*温度历史最小值*/
    short  temperature_current;  /*温度当前值*/
    
    uint8_t light_start_on;    /*光强度启动状态*/
    uint8_t light_wifi_on;     /*光强度WiFi传输启动状态*/
    uint8_t  light_max;     /*光强度历史最大值*/
    uint8_t  light_min;     /*光强度历史最小值*/
    uint8_t  light_current; /*光强度当前值*/    
    
    uint8_t compass_start_on;      /*指南针启动状态*/
    uint8_t compass_wifi_on;       /*指南针WiFi传输启动状态*/  
    uint16_t compass_angle_val; /*指南针角度值*/
    
}EM_operate_t;                  /*环境监测操作结构体类型*/

void desk_generate(void);              /*桌面产生*/
void spinner(void);                    /*加载器产生，放置于music与video*/
void EM_generate(void);                /*EM环境监测界面产生*/
void EM_temperature_for_RTOS(void);    /*温度传感器信号采集，此函数在RTOS对应环境监测任务运行*/
void EM_light_for_RTOS(void);          /*光强度传感器信号采集，此函数在RTOS对应环境监测任务运行*/
void EM_compass_for_RTOS(void);        /*磁场（指南针）传感器信号采集，此函数在RTOS对应环境监测任务运行*/
void list(void);                       /*列表界面产生,放置于设置*/
void dropdown(void);                   /*下拉列表界面产生，放置于录音*/
void delate_spinner(void);

void Offmain_Onfilemanagement(void);
void Offfilemanagement_Onmain(void);
void first_flush_file_management(void);
void file_list_generate(void);

void delete_myfile_list(void);              /*删除文件列表*/
void file_list_flush(uint8_t * path);       /*刷新文件列表*/
void mylv_music_play_circular(void);        /*全局循环*/



#endif // _MY_GUI_H







