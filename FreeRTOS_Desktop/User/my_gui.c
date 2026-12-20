#include "ff.h"
#include "my_gui.h"
#include "lvgl.h"
#include "stdio.h"
#include "freertos.h"
#include "./FATFS/fattester.h"
#include "semphr.h"
#include "lv_draw_img.h"
#include "lvFreeRTOS_demos.h"
#include "./WAV_PLAYER/wav_player.h"
#include "./BSP/DS18B20/ds18b20.h"
#include "./BSP/PWR/pwr.h"
#include "./BSP/LSENS/lsens.h"
#include "./BSP/ST480MC/st480mc.h"
//extern lv_font_t myFont16;      /*声明自定义中文字库*/
LV_FONT_DECLARE(myFont16);        /*外部Flash的bin字库*/
LV_FONT_DECLARE(myFont12);        /*内部Flash大数组*/


extern uint32_t notify_value;   /*声明全局变量通知*/
extern _m_fattester fattester;
extern __WaveHeader_t wav_head;    /*wav文件头结构体*/

/********************环境监测相关变量和函数定义与声明start******************/
lv_obj_t *EM_obj;
void EM_event_cb(lv_event_t*e);
/*********************环境监测相关变量和函数定义与声明end*************************/


/*********************camer及music相关变量及函数定义与声明start***************/
lv_obj_t*desk_obj;
lv_obj_t*music_obj;
lv_obj_t*camera_obj;
lv_obj_t*checkbox_obj;
void music_event_cb(lv_event_t*e);
/*********************camer及music相关变量及函数定义与声明end*****************/

/*************服务于主界面的“低功耗”按钮相关变量及函数的声明start**********/
lv_obj_t*lowpower_obj;
void lowpwr_cion_cb(lv_event_t*e);
/**************服务于主界面的“低功耗”按钮相关变量及函数的声明end***********/

lv_obj_t*setting_obj;
lv_obj_t*picture_obj;
lv_obj_t*audio_obj;
lv_obj_t *btn_exit;
//lv_obj_t*file_obj;      /*文件管理*/

void desk_generate(void);/*桌面产生*/
void spinner(void);/*加载器产生，放置于music与video*/
void dropdown(void);/*下拉列表界面产生，放置于录音*/

/*************服务于主界面的setting按钮相关变量及函数的声明start*******/
lv_obj_t*setting_desk_obj;
lv_obj_t*drodown_btn_exit;
void dropdown_appear(void);/*下拉列表界面产生*/
void dropdown_disappear(void);/*下拉列表界面隐藏*/
/*************服务于主界面的setting按钮相关变量及函数的声明end*********/


/*************服务于主界面图片的函数声明与变量定义code_start************/
lv_obj_t *picture_obj;
void picture_event_cb(lv_event_t*e);

/*************服务于主界面图片函数声明与变量定义code_end****************/


/*************服务于主界面文件管理函数声明与变量定义code_start***********/
lv_obj_t*file_obj;
static void file_event_cb(lv_event_t*e);              /*文件管理事件回调函数*/
void file_list_generate(void);                        /*文件管理列表绘制函数*/
file_management_t *file_management_struct;            /*文件管理结构体*/
/*************服务于主界面文件管理函数声明与变量定义code_end*************/


/*************服务于主界面text文本事件回调声明与变量定义code_start********/
lv_obj_t*text_obj;
void text_event_cb(lv_event_t* e);
/*************服务于主界面text文本事件回调函数声明与变量定义code_end******/


static void event_cb(lv_event_t * e)
{
     lv_event_code_t  code=lv_event_get_code(e);
     lv_obj_t * target=lv_event_get_target(e);
     if(code==LV_EVENT_PRESSED)
    {
          notify_value|=0x00000001;
    }
     else if(code==LV_EVENT_CLICKED)
        {
        if(target==btn_exit)
          {
              //desk_generate();/*桌面产生*//*重复删除与创建导致程序崩溃*/
          }
          else if(target==setting_obj)
          {
              dropdown_appear();/*下拉列表界面产生*/
          }
          else if(target==drodown_btn_exit)
          {
              dropdown_disappear();/*下拉列表界面隐藏*/
          }

        }

}

/***********************************************桌面code_start*************************************************/


void desk_generate(void)/*桌面产生*/
{
    desk_obj=lv_obj_create(lv_scr_act());/*创建桌面背景*/
    lv_obj_set_size(desk_obj,790,470);
    lv_obj_center(desk_obj); 
    lv_obj_set_style_bg_color(desk_obj,lv_color_hex(0xffff00),LV_STATE_DEFAULT); /*设置颜色*/
    lv_obj_set_style_bg_opa(desk_obj,150,LV_STATE_DEFAULT);  /*设置透明度*/
  
   // lv_img_set_src(desk_obj,"T:/示例图片/backg2.bmp");    /*系统栈及任务栈过小导致图片打开失败*/   /*TF卡及外部Flash均能正常访问*/
                                                            /*SRAM内存不足使得全屏800*480jpg图像解码失败*/
                                                            /*可以打开480*610大小的jpg图片*/
//    lv_obj_set_style_border_color(desk_obj,lv_color_hex(0x0000ff),LV_STATE_DEFAULT);
//    lv_obj_set_style_shadow_color(desk_obj,lv_color_hex(0x00ff00),LV_STATE_DEFAULT);
//    lv_obj_set_style_shadow_opa(desk_obj,200,LV_STATE_DEFAULT);
//    lv_obj_set_style_bg_color(desk_obj,lv_color_hex(0x000000),LV_STATE_DEFAULT);
    
     /*音乐*/
    
    music_obj=lv_btn_create(desk_obj);
    lv_obj_set_style_radius(music_obj,20,0);   /*设置按钮部件圆角*/
    lv_obj_set_size(music_obj,100,100);
    lv_obj_align_to(music_obj,desk_obj,LV_ALIGN_TOP_LEFT,48,28);
    lv_obj_set_style_bg_img_src(music_obj,"F:/myicon/音乐.bmp",0);    /*设置按钮部件背景图片源*/
    lv_obj_set_style_bg_img_opa(music_obj,LV_OPA_COVER,0);            /*将图片在按钮部件满铺*/
    lv_obj_set_style_bg_opa(music_obj,LV_OPA_TRANSP,0);               /*设置按钮为全透明*/
    lv_obj_set_style_clip_corner(music_obj,true,0);                   /*设置允许裁剪（配合圆角设置），不设此项圆角将失效*/

     lv_obj_add_event_cb(music_obj,music_event_cb,LV_EVENT_CLICKED,NULL);
     lv_obj_add_event_cb(music_obj,music_event_cb,LV_EVENT_PRESSED,NULL);

    lv_obj_t *music_lb=lv_label_create(desk_obj);
    lv_obj_set_style_text_font(music_lb,&myFont12,0);
    lv_label_set_text(music_lb,"音乐");
    lv_obj_align_to(music_lb,music_obj,LV_ALIGN_OUT_BOTTOM_MID,0,2);
    
//    wav_get_fmt_info("1:/MUSIC/刘德华-当我遇上你.wav");

    /*相机*/
    camera_obj=lv_btn_create(desk_obj);
    lv_obj_set_style_radius(camera_obj,20,0);
    lv_obj_set_size(camera_obj,100,100);
    lv_obj_align_to(camera_obj,desk_obj,LV_ALIGN_TOP_MID,0,28);
    lv_obj_set_style_bg_img_src(camera_obj,"F:/myicon/摄像头.bmp",0);
    lv_obj_set_style_bg_img_opa(camera_obj,LV_OPA_COVER,0);
    lv_obj_set_style_bg_opa(camera_obj,LV_OPA_TRANSP,0);
    lv_obj_set_style_clip_corner(camera_obj,true,0);

     lv_obj_add_event_cb(camera_obj,event_cb,LV_EVENT_CLICKED,NULL);
     lv_obj_add_event_cb(camera_obj,event_cb,LV_EVENT_PRESSED,NULL);

    lv_obj_t *camera_lb=lv_label_create(desk_obj);
    lv_obj_set_style_text_font(camera_lb,&myFont12,0);
    lv_label_set_text(camera_lb,"相机");
    lv_obj_align_to(camera_lb,camera_obj,LV_ALIGN_OUT_BOTTOM_MID,0,2);

     /*设置*/
    setting_obj=lv_btn_create(desk_obj);
    lv_obj_set_style_radius(setting_obj,20,0);
    lv_obj_set_size(setting_obj,100,100);
    lv_obj_align_to(setting_obj,desk_obj,LV_ALIGN_TOP_RIGHT,-48,28);
    lv_obj_set_style_bg_img_src(setting_obj,"F:/myicon/设置.bmp",0);
    lv_obj_set_style_bg_img_opa(setting_obj,LV_OPA_COVER,0);
    lv_obj_set_style_bg_opa(setting_obj,LV_OPA_TRANSP,0);
    lv_obj_set_style_clip_corner(setting_obj,true,0);
     
     lv_obj_add_event_cb(setting_obj,event_cb,LV_EVENT_PRESSED,NULL);
     lv_obj_add_event_cb(setting_obj,event_cb,LV_EVENT_CLICKED,NULL);

    lv_obj_t *setting_lb=lv_label_create(desk_obj);
    lv_obj_set_style_text_font(setting_lb,&myFont12,0);
    lv_label_set_text(setting_lb,"设置");
    lv_obj_align_to(setting_lb,setting_obj,LV_ALIGN_OUT_BOTTOM_MID,0,2);

     /*环境监测*/
    EM_obj=lv_btn_create(desk_obj);
    lv_obj_set_style_radius(EM_obj,20,0);
    lv_obj_set_size(EM_obj,100,100);
    lv_obj_align_to(EM_obj,desk_obj,LV_ALIGN_LEFT_MID,48,0);
    lv_obj_set_style_bg_img_src(EM_obj,"F:/myicon/环境监测.bmp",0);
    lv_obj_set_style_bg_img_opa(EM_obj,LV_OPA_COVER,0);
    lv_obj_set_style_bg_opa(EM_obj,LV_OPA_TRANSP,0);
    lv_obj_set_style_clip_corner(EM_obj,true,0);

     lv_obj_add_event_cb(EM_obj,EM_event_cb,LV_EVENT_CLICKED,NULL);
     lv_obj_add_event_cb(EM_obj,EM_event_cb,LV_EVENT_PRESSED,NULL);

    lv_obj_t *EM_lb=lv_label_create(desk_obj);
    lv_obj_set_style_text_font(EM_lb,&myFont12,0);
    lv_label_set_text(EM_lb,"环境监测");   /*在按钮内部写汉字“流水灯”报错，可能汉字占内存更大*/
    lv_obj_align_to(EM_lb,EM_obj,LV_ALIGN_OUT_BOTTOM_MID,0,2);
    
     /*图片*/
    picture_obj=lv_btn_create(desk_obj);
    lv_obj_set_style_radius(picture_obj,20,0);
    lv_obj_set_size(picture_obj,100,100);
    lv_obj_align_to(picture_obj,desk_obj,LV_ALIGN_CENTER,0,0);
    lv_obj_set_style_bg_img_src(picture_obj,"F:/myicon/相册.bmp",0);
    lv_obj_set_style_bg_img_opa(picture_obj,LV_OPA_COVER,0);
    lv_obj_set_style_bg_opa(picture_obj,LV_OPA_TRANSP,0);
    lv_obj_set_style_clip_corner(picture_obj,true,0);
    
     lv_obj_add_event_cb(picture_obj,picture_event_cb,LV_EVENT_CLICKED,NULL);
     lv_obj_add_event_cb(picture_obj,picture_event_cb,LV_EVENT_PRESSED,NULL);

    lv_obj_t *picture_lb=lv_label_create(desk_obj);
    lv_obj_set_style_text_font(picture_lb,&myFont12,0);
    lv_label_set_text(picture_lb,"图片");
    lv_obj_align_to(picture_lb,picture_obj,LV_ALIGN_OUT_BOTTOM_MID,0,2);
    
     /*录音*/
    audio_obj=lv_btn_create(desk_obj);
    lv_obj_set_style_radius(audio_obj,20,0);
    lv_obj_set_size(audio_obj,100,100);
    lv_obj_align_to(audio_obj,desk_obj,LV_ALIGN_RIGHT_MID,-48,0);
    lv_obj_set_style_bg_img_src(audio_obj,"F:/myicon/录音.bmp",0);
    lv_obj_set_style_bg_img_opa(audio_obj,LV_OPA_COVER,0);
    lv_obj_set_style_bg_opa(audio_obj,LV_OPA_TRANSP,0);
    lv_obj_set_style_clip_corner(audio_obj,true,0);

//     lv_obj_add_event_cb(beep_obj,event_cb,LV_EVENT_PRESSED,NULL);/*重复往beep添加事件导致程序崩溃*/

     lv_obj_add_event_cb(audio_obj,event_cb,LV_EVENT_CLICKED,NULL);
     lv_obj_add_event_cb(audio_obj,event_cb,LV_EVENT_PRESSED,NULL);

    lv_obj_t *audio_lb=lv_label_create(desk_obj);
    lv_obj_set_style_text_font(audio_lb,&myFont12,0);
    lv_label_set_text(audio_lb,"录音");
    lv_obj_align_to(audio_lb,audio_obj,LV_ALIGN_OUT_BOTTOM_MID,0,2);
    
     /*低功耗*/
    lowpower_obj=lv_btn_create(desk_obj);
    lv_obj_set_style_radius(lowpower_obj,20,0);
    lv_obj_set_size(lowpower_obj,100,100);
    lv_obj_align_to(lowpower_obj,desk_obj,LV_ALIGN_BOTTOM_MID,0,-28);
    lv_obj_set_style_bg_img_src(lowpower_obj,"F:/myicon/低功耗.bmp",0);
    lv_obj_set_style_bg_img_opa(lowpower_obj,LV_OPA_COVER,0);
    lv_obj_set_style_bg_opa(lowpower_obj,LV_OPA_TRANSP,0);
    lv_obj_set_style_clip_corner(lowpower_obj,true,0);     

    lv_obj_add_event_cb(lowpower_obj,lowpwr_cion_cb,LV_EVENT_CLICKED,NULL);
    lv_obj_add_event_cb(lowpower_obj,lowpwr_cion_cb,LV_EVENT_PRESSED,NULL);

    lv_obj_t *lowpower_lb=lv_label_create(desk_obj);
    lv_obj_set_style_text_font(lowpower_lb,&myFont12,0);
    lv_label_set_text(lowpower_lb," 低功耗 ");
    lv_obj_align_to(lowpower_lb,lowpower_obj,LV_ALIGN_OUT_BOTTOM_MID,0,2);
    
    /*文件管理*/
    file_obj=lv_btn_create(desk_obj);
    lv_obj_set_style_radius(file_obj,20,0);
    lv_obj_set_size(file_obj,100,100);
    lv_obj_align_to(file_obj,desk_obj,LV_ALIGN_BOTTOM_RIGHT,-48,-28);
    lv_obj_set_style_bg_img_src(file_obj,"F:/myicon/文件管理.bmp",0);
    lv_obj_set_style_bg_img_opa(file_obj,LV_OPA_COVER,0);
    lv_obj_set_style_bg_opa(file_obj,LV_OPA_TRANSP,0);
    lv_obj_set_style_clip_corner(file_obj,true,0);             

    lv_obj_add_event_cb(file_obj,file_event_cb,LV_EVENT_CLICKED,NULL);             /*添加事件回调函数,按下放开后触发*/
    lv_obj_add_event_cb(file_obj,file_event_cb,LV_EVENT_PRESSED,NULL);

    lv_obj_t*file_lb=lv_label_create(desk_obj);
    lv_obj_set_style_text_font(file_lb,&myFont12,0);
    lv_label_set_text(file_lb,"文件");                                             /*设置文件管理图标名称*/
    lv_obj_align_to(file_lb,file_obj,LV_ALIGN_OUT_BOTTOM_MID,0,2);                 /*文字设置与文件管理按钮中央*/

    file_management_struct=(file_management_t*)mymalloc(SRAMCCM,sizeof(file_management_t));   /*为绝对目录路径缓冲申请内存*/
    file_management_struct->app=0;/*初始化为无app占用*/

    /*text文本阅读*/
    text_obj=lv_btn_create(desk_obj);
    lv_obj_set_style_radius(text_obj,20,0);
    lv_obj_set_size(text_obj,100,100);
    lv_obj_align_to(text_obj,desk_obj,LV_ALIGN_BOTTOM_LEFT,48,-28);
    lv_obj_set_style_bg_img_src(text_obj,"F:/myicon/TEXT.bmp",0);
    lv_obj_set_style_bg_img_opa(text_obj,LV_OPA_COVER,0);
    lv_obj_set_style_bg_opa(text_obj,LV_OPA_TRANSP,0);
    lv_obj_set_style_clip_corner(text_obj,true,0); 
    
    lv_obj_add_event_cb(text_obj,text_event_cb,LV_EVENT_CLICKED,NULL);             /*添加事件回调函数,按下放开后触发*/
    lv_obj_add_event_cb(text_obj,text_event_cb,LV_EVENT_PRESSED,NULL);
    
    lv_obj_t*text_lb=lv_label_create(desk_obj);
    lv_obj_set_style_text_font(text_lb,&myFont12,0);
    lv_label_set_text(text_lb,"文本");                                             /*设置文件管理图标名称*/
    lv_obj_align_to(text_lb,text_obj,LV_ALIGN_OUT_BOTTOM_MID,0,2);                 /*文字设置与文件管理按钮中央*/ 


}

/***********************************************桌面code_end*************************************************/


/***********************************************************环境监测相关变量、函数定义code_start*****************************************************************/
lv_obj_t*EM_bg_obj;             /*EM主背景框*/
EM_operate_t EM_operate_struct; /*环境监测操作结构体*/
extern TaskHandle_t task_EM_handle; /*此任务句柄在lvFreeRTOS_demos.c中被定义*/
/****************温度*********************/
lv_obj_t*EM_temperature_bg;                       /*背景框*/
lv_obj_t*EM_temperature_meter;                    /*仪表*/
 lv_meter_scale_t*EM_temperature_scale;           /*刻度*/
 lv_meter_indicator_t*EM_temperature_indicat;     /*指针*/
lv_obj_t*EM_temperature_switch;                   /*启动开关*/
lv_obj_t*EM_temperature_switch_wifi;              /*WiFi传输*/
lv_obj_t*temperature_max_lb;
 lv_obj_t*temperature_min_lb;
lv_obj_t*temperature_current_lb;
/****************温度*********************/

/****************光强度*********************/
lv_obj_t*EM_light_bg;                         /*背景框*/
lv_obj_t*EM_light_meter;                      /*仪表*/
 lv_meter_scale_t*EM_light_scale;             /*刻度*/
lv_meter_indicator_t*EM_light_indicat;        /*指针*/
lv_obj_t*EM_light_switch;                     /*启动开关*/
lv_obj_t*EM_light_switch_wifi;                /*WiFi传输*/
lv_obj_t*light_max_lb;
 lv_obj_t*light_min_lb;
lv_obj_t*light_current_lb;
/****************光强度*********************/

/****************指南针*********************/
lv_obj_t*EM_compass_bg;                                /*背景框*/
lv_obj_t*EM_compass_meter;                             /*仪表*/
 lv_meter_scale_t*EM_compass_scale;                    /*刻度*/
lv_meter_indicator_t*EM_compass_indicat;               /*指针*/
lv_obj_t*EM_compass_switch;                            /*启动开关*/
lv_obj_t*EM_compass_switch_wifi;                       /*WiFi传输*/
/****************指南针*********************/

void EM_temperature_for_RTOS(void)
{
    if(EM_operate_struct.temperature_start_on)/*如果温度传感器启动检测*/
    {
        EM_operate_struct.temperature_current=ds18b20_get_temperature();/*获取温度值,获取的温度值比实际大十倍（保留一位2小数点）*/
        if(EM_operate_struct.temperature_max<EM_operate_struct.temperature_current)   /*记录最大值（正负号未处理）*/
        {
            EM_operate_struct.temperature_max=EM_operate_struct.temperature_current;
            if(EM_operate_struct.temperature_max>700)
            {
                EM_operate_struct.temperature_max=700;
                EM_operate_struct.temperature_current=700;
            }
        }
        if(EM_operate_struct.temperature_min>EM_operate_struct.temperature_current) /*记录最小值（正负号未处理）*/
        {
            EM_operate_struct.temperature_min=EM_operate_struct.temperature_current;
            if(EM_operate_struct.temperature_min<-100)
            {
                EM_operate_struct.temperature_max=-100;
                EM_operate_struct.temperature_current=-100;
            }        
        }
        
 if(EM_operate_struct.temperature_current<0)   /*当前值为负数时LVGL显示当前值*/
 {
   EM_operate_struct.temperature_current=-EM_operate_struct.temperature_current;/*转为正数*/
   lv_label_set_text_fmt(temperature_current_lb,"当前值:  -%d.%d",(EM_operate_struct.temperature_current/10),(EM_operate_struct.temperature_current%10));
 }
 else /*当前值为正数时LVGL显示当前值*/
 {
   lv_label_set_text_fmt(temperature_current_lb,"当前值:  %d.%d",(EM_operate_struct.temperature_current/10),(EM_operate_struct.temperature_current%10));
 }
 
 
 if(EM_operate_struct.temperature_max<0)   /*最大值为负数时LVGL显示最大值*/
 {
   EM_operate_struct.temperature_max=-EM_operate_struct.temperature_max;/*转为正数*/
   lv_label_set_text_fmt(temperature_max_lb,"历史最大值:  -%d.%d",(EM_operate_struct.temperature_max/10),(EM_operate_struct.temperature_max%10));
 }
 else /*历史最大值为正数时LVGL显示最大值*/
 {
   lv_label_set_text_fmt(temperature_max_lb,"历史最大值:  %d.%d",(EM_operate_struct.temperature_max/10),(EM_operate_struct.temperature_max%10));
 } 

 
 if(EM_operate_struct.temperature_min<0)   /*最小值为负数时LVGL显示最小值*/
 {
   EM_operate_struct.temperature_min=-EM_operate_struct.temperature_min;/*转为正数*/
   lv_label_set_text_fmt(temperature_min_lb,"历史最小值:  -%d.%d",(EM_operate_struct.temperature_min/10),(EM_operate_struct.temperature_min%10));
 }
 else /*当前值为正数时LVGL显示最小值*/
 {
   lv_label_set_text_fmt(temperature_min_lb,"历史最小值:  %d.%d",(EM_operate_struct.temperature_min/10),(EM_operate_struct.temperature_min%10));
 } 
        
        lv_meter_set_indicator_value(EM_temperature_meter,EM_temperature_indicat,(EM_operate_struct.temperature_current/10));/*设置LVGL仪表指针值*/
    }
}

void EM_light_for_RTOS(void)
{
    
    if(EM_operate_struct.light_start_on)
    {
        EM_operate_struct.light_current= lsens_get_val();  /*获取光强度值*/
        if(EM_operate_struct.light_current>EM_operate_struct.light_max)  /*如果当前值大于上一次的最大值*/
        {
            EM_operate_struct.light_max=EM_operate_struct.light_current;
        }
    
        if(EM_operate_struct.light_current<EM_operate_struct.light_min)   /*如果当前值小于上一次的最小值*/
        {
            EM_operate_struct.light_min=EM_operate_struct.light_current;
        }
  
        lv_label_set_text_fmt(light_max_lb,"历史最大值:  %d",EM_operate_struct.light_max);   /*显示最大值*/
        lv_label_set_text_fmt(light_min_lb,"历史最小值:  %d",EM_operate_struct.light_min);   /*显示最小值*/
        lv_label_set_text_fmt(light_current_lb,"当前值:  %d",EM_operate_struct.light_current);   /*显示当前值值*/
        lv_meter_set_indicator_value(EM_light_meter,EM_light_indicat,EM_operate_struct.light_current); /*将当前值设为仪表指针值*/
    
    }

}

void EM_compass_for_RTOS(void)
{
    if(EM_operate_struct.compass_start_on)
    {
        
        uint8_t angle_data[7];
        st480mc_set_single_mode();          /* 设置磁场监测模式(单次)*/
        st480mc_read_xyz(angle_data); /*获取坐标至缓冲*/
        EM_operate_struct.compass_angle_val=st480mc_get_angle(angle_data); /*获取角度*/
        lv_meter_set_indicator_value(EM_compass_meter,EM_compass_indicat,EM_operate_struct.compass_angle_val); /*将当前值设为仪表指针值*/
        lv_meter_set_scale_range(EM_compass_meter,EM_compass_scale,0,360,360,(270-EM_operate_struct.compass_angle_val));  /*仪表的0起始位置在三点钟方向*/
    
    }    
}


void EM_StartAndWifi_switch_cb(lv_event_t*e)
{
    
    lv_obj_t*target=lv_event_get_target(e);/*获取当前触发事件的对象*/
    uint8_t switch_state=lv_obj_has_state(target,LV_STATE_CHECKED);  /*开关打开返回true,关闭则返回false*/
    if(lv_event_get_code(e)==LV_EVENT_VALUE_CHANGED)
    {   
        if(target==EM_temperature_switch)
        {
            if(switch_state)  /*如果开关打开*/
            {
                EM_operate_struct.temperature_start_on=1;/*标记开关已启动*/
            }
            else
            {
                EM_operate_struct.temperature_start_on=0;/*标记开关关闭*/
            }
        }
        else if(target==EM_temperature_switch_wifi)
        {
            if(switch_state)/*如果开关打开*/
            {
                
            }
            else
            {
            
            }        
        }
        else if(target==EM_light_switch)
        {
            if(switch_state) /*如果开关打开*/
            {
                EM_operate_struct.light_start_on=1;/*标记开关已启动*/
            }
            else
            {
                EM_operate_struct.light_start_on=0;/*标记开关关闭*/
            }        
        }
        else if(target==EM_light_switch_wifi)
        {
            if(switch_state) /*如果开关打开*/
            {
                
            }
            else
            {
            
            }        
        }
        else if(target==EM_compass_switch)
        {
            if(switch_state)/*如果开关打开*/
            {
                EM_operate_struct.compass_start_on=1;/*标记开关已启动*/
            }
            else
            {
                EM_operate_struct.compass_start_on=0;/*标记开关关闭*/
            }        
        }
        else if(target==EM_compass_switch_wifi)
        {
            if(switch_state)/*如果开关打开*/
            {
                
            }
            else
            {
            
            }        
        }    
    }    
}


void EM_exit_event_cb(lv_event_t*e)
{
    lv_obj_add_flag(EM_bg_obj,LV_OBJ_FLAG_HIDDEN);    /*隐藏低功耗界面*/
    lv_obj_del_async(EM_bg_obj);                      /*异步删除低功耗界面*/
    EM_operate_struct.EM_task_on=0;                   /*挂起RTOS环境监测任务*/
    desk_generate();                                  /*创建桌面*/    
}


void EM_generate(void)
{
        /*初始化环境监测操作结构体*/
        EM_operate_struct.EM_task_on=1;                    /*启动RTOS环境监测任务*/
        EM_operate_struct.temperature_wifi_on=0;     /*true,false*/
        EM_operate_struct.temperature_start_on=0;
        EM_operate_struct.temperature_min=0;
        EM_operate_struct.temperature_max=0;
        EM_operate_struct.temperature_current=0;
        EM_operate_struct.light_wifi_on=0;
        EM_operate_struct.light_start_on=0;
        EM_operate_struct.light_min=0;
        EM_operate_struct.light_max=0;
        EM_operate_struct.light_current=0;
        EM_operate_struct.compass_angle_val=0;
        EM_operate_struct.compass_start_on=0;
        /*初始化环境监测操作结构体*/
    
        /*主背景框设置*/
        EM_bg_obj=lv_obj_create(lv_scr_act());
        lv_obj_set_style_text_font(EM_bg_obj,&myFont12,0);/*设置中文字体,以此为父对象的部件都生效*/
        lv_obj_set_size(EM_bg_obj,800,480);
        lv_obj_center(EM_bg_obj);
        lv_obj_set_style_border_color(EM_bg_obj,lv_color_hex(0x00ff00),LV_STATE_DEFAULT);
        /*主背景框设置*/

        lv_obj_t * exit_btn=lv_btn_create(EM_bg_obj);/*创建退出按钮*/
        lv_obj_set_size(exit_btn,60,30);
        lv_obj_align(exit_btn,LV_ALIGN_TOP_RIGHT,-20,-10);
        lv_obj_t*exit_btn_lb=lv_label_create(exit_btn);
        lv_obj_center(exit_btn_lb);
        lv_label_set_text(exit_btn_lb," 退出 ");
        lv_obj_add_event_cb(exit_btn,EM_exit_event_cb,LV_EVENT_CLICKED,NULL);/*添加事件回调函数，点击触发,用户数据NULL*/

        /***********************************温度采集**************************/
        EM_temperature_bg=lv_obj_create(EM_bg_obj);     /*创建温度数据背景*/
        lv_obj_set_size(EM_temperature_bg,240,320);
        lv_obj_align(EM_temperature_bg,LV_ALIGN_CENTER,-245,-20);
        EM_temperature_meter=lv_meter_create(EM_temperature_bg);/*创建仪表*/
         lv_obj_set_style_border_color(EM_temperature_meter,lv_color_hex(0xff0000),LV_STATE_DEFAULT);/*设置背景框颜色*/
        lv_obj_set_size(EM_temperature_meter,180,180);
        lv_obj_align(EM_temperature_meter,LV_ALIGN_BOTTOM_MID,0,0);
        EM_temperature_scale=lv_meter_add_scale(EM_temperature_meter);/*添加刻度*/
        lv_meter_set_scale_ticks(EM_temperature_meter,EM_temperature_scale,81,2,5,lv_palette_main(LV_PALETTE_GREY));/*设置小刻度灰色刻度*/
        lv_meter_set_scale_major_ticks(EM_temperature_meter,EM_temperature_scale,10,3,10,lv_color_black(),10);/*设置主刻度*/
        EM_temperature_indicat=lv_meter_add_needle_line(EM_temperature_meter,EM_temperature_scale,2,lv_color_black(),10);/*添加仪表指针*/
        lv_meter_set_scale_range(EM_temperature_meter,EM_temperature_scale,-10,70,300,120);  /*仪表的0起始位置在三点钟方向*/
       
        lv_obj_t*temperature_name_lb=lv_label_create(EM_bg_obj);
        lv_obj_align_to(temperature_name_lb,EM_temperature_bg,LV_ALIGN_OUT_TOP_LEFT,10,0);
        lv_label_set_text(temperature_name_lb,"温度检测:");
        temperature_max_lb=lv_label_create(EM_temperature_bg);
        lv_obj_align(temperature_max_lb,LV_ALIGN_TOP_LEFT,10,0);
        lv_label_set_text(temperature_max_lb,"历史最大值:");
        temperature_min_lb=lv_label_create(EM_temperature_bg);
        lv_obj_align(temperature_min_lb,LV_ALIGN_TOP_LEFT,10,20);
        lv_label_set_text(temperature_min_lb,"历史最小值:");
        temperature_current_lb=lv_label_create(EM_temperature_bg);
        lv_obj_align(temperature_current_lb,LV_ALIGN_TOP_LEFT,10,40);
        lv_label_set_text(temperature_current_lb,"当前值:");

        lv_obj_set_style_border_color(EM_temperature_bg,lv_color_hex(0xff0000),LV_STATE_DEFAULT);
        EM_temperature_switch=lv_switch_create(EM_bg_obj);/*温度采集启动开关*/
        lv_obj_align_to(EM_temperature_switch,EM_temperature_bg,LV_ALIGN_OUT_BOTTOM_LEFT,20,30);
        lv_obj_t* EM_temperature_switch_lb=lv_label_create(EM_bg_obj);
        lv_label_set_text(EM_temperature_switch_lb,"启动");
        lv_obj_align_to(EM_temperature_switch_lb,EM_temperature_switch,LV_ALIGN_OUT_TOP_MID,0,0);
        lv_obj_add_event_cb(EM_temperature_switch,EM_StartAndWifi_switch_cb,LV_EVENT_VALUE_CHANGED,NULL); /*添加事件回调函数，点击触发,用户数据NULL*/
        
        EM_temperature_switch_wifi=lv_switch_create(EM_bg_obj);/*温度采集wifi启动开关*/
        lv_obj_align_to(EM_temperature_switch_wifi,EM_temperature_bg,LV_ALIGN_OUT_BOTTOM_RIGHT,-20,30);
         lv_obj_t* EM_temperature_switch_wifi_lb=lv_label_create(EM_bg_obj);
         lv_label_set_text(EM_temperature_switch_wifi_lb,"WIFI");
        lv_obj_align_to(EM_temperature_switch_wifi_lb,EM_temperature_switch_wifi,LV_ALIGN_OUT_TOP_MID,0,0);
        lv_obj_add_event_cb(EM_temperature_switch_wifi,EM_StartAndWifi_switch_cb,LV_EVENT_VALUE_CHANGED,NULL); /*添加事件回调函数，点击触发,用户数据NULL*/

        /***********************************温度采集**************************/

        /***********************************光强度采集**************************/
        EM_light_bg=lv_obj_create(EM_bg_obj);            /*创建光强度背景*/
        lv_obj_set_size(EM_light_bg,240,320);
        lv_obj_align(EM_light_bg,LV_ALIGN_CENTER,245,-20);
        lv_obj_set_style_border_color(EM_light_bg,lv_color_hex(0x00ff00),LV_STATE_DEFAULT);
        EM_light_meter=lv_meter_create(EM_light_bg);      /*创建仪表*/
         lv_obj_set_style_border_color(EM_light_meter,lv_color_hex(0x00ff00),LV_STATE_DEFAULT);
        lv_obj_set_size(EM_light_meter,180,180);
        lv_obj_align(EM_light_meter,LV_ALIGN_BOTTOM_MID,0,0);
        EM_light_scale=lv_meter_add_scale(EM_light_meter);/*添加刻度*/
        lv_meter_set_scale_ticks(EM_light_meter,EM_light_scale,51,2,5,lv_palette_main(LV_PALETTE_GREY));    /*设置小刻度灰色刻度*/
        lv_meter_set_scale_major_ticks(EM_light_meter,EM_light_scale,10,3,10,lv_color_black(),10);          /*设置主刻度*/
        EM_light_indicat=lv_meter_add_needle_line(EM_light_meter,EM_light_scale,2,lv_color_black(),10);     /*添加仪表指针*/
        lv_meter_set_scale_range(EM_light_meter,EM_light_scale,0,100,270,135);                              /*仪表的0起始位置在三点钟方向*/
        
        lv_obj_t*light_name_lb=lv_label_create(EM_bg_obj);
        lv_obj_align_to(light_name_lb,EM_light_bg,LV_ALIGN_OUT_TOP_LEFT,10,0);
        lv_label_set_text(light_name_lb,"光强度检测:");
        light_max_lb=lv_label_create(EM_light_bg);
        lv_obj_align(light_max_lb,LV_ALIGN_TOP_LEFT,10,0);
        lv_label_set_text(light_max_lb,"历史最大值:");
        light_min_lb=lv_label_create(EM_light_bg);
        lv_obj_align(light_min_lb,LV_ALIGN_TOP_LEFT,10,20);
        lv_label_set_text(light_min_lb,"历史最小值:");
        light_current_lb=lv_label_create(EM_light_bg);
        lv_obj_align(light_current_lb,LV_ALIGN_TOP_LEFT,10,40);
        lv_label_set_text(light_current_lb,"当前值:");

        EM_light_switch=lv_switch_create(EM_bg_obj);      /*光强度采集启动开关*/
        lv_obj_align_to(EM_light_switch,EM_light_bg,LV_ALIGN_OUT_BOTTOM_LEFT,20,30);
        lv_obj_t* EM_light_switch_lb=lv_label_create(EM_bg_obj);
        lv_label_set_text(EM_light_switch_lb,"启动");
        lv_obj_align_to(EM_light_switch_lb,EM_light_switch,LV_ALIGN_OUT_TOP_MID,0,0);
        lv_obj_add_event_cb(EM_light_switch,EM_StartAndWifi_switch_cb,LV_EVENT_VALUE_CHANGED,NULL); /*添加事件回调函数，点击触发,用户数据NULL*/
        
        EM_light_switch_wifi=lv_switch_create(EM_bg_obj);  /*光强度采集wifi启动开关*/
        lv_obj_align_to(EM_light_switch_wifi,EM_light_bg,LV_ALIGN_OUT_BOTTOM_RIGHT,-20,30);
        lv_obj_t* EM_light_switch_wifi_lb=lv_label_create(EM_bg_obj);
        lv_label_set_text(EM_light_switch_wifi_lb,"WIFI");
        lv_obj_align_to(EM_light_switch_wifi_lb,EM_light_switch_wifi,LV_ALIGN_OUT_TOP_MID,0,0);
        lv_obj_add_event_cb(EM_light_switch_wifi,EM_StartAndWifi_switch_cb,LV_EVENT_VALUE_CHANGED,NULL); /*添加事件回调函数，点击触发,用户数据NULL*/
         /***********************************光强度采集**************************/

          /***********************************指南针**************************/
        EM_compass_bg=lv_obj_create(EM_bg_obj);                 /*创建指南针背景*/
        lv_obj_set_size(EM_compass_bg,240,320);
        lv_obj_align(EM_compass_bg,LV_ALIGN_CENTER,0,-20);
        lv_obj_set_style_border_color(EM_compass_bg,lv_color_hex(0x0000ff),LV_STATE_DEFAULT);
        EM_compass_meter=lv_meter_create(EM_compass_bg);         /*创建仪表*/
         lv_obj_set_style_border_color(EM_compass_meter,lv_color_hex(0x0000ff),LV_STATE_DEFAULT);
        lv_obj_set_size(EM_compass_meter,180,180);
        lv_obj_align(EM_compass_meter,LV_ALIGN_BOTTOM_MID,0,0);
        EM_compass_scale=lv_meter_add_scale(EM_compass_meter);   /*添加刻度*/
        lv_meter_set_scale_ticks(EM_compass_meter,EM_compass_scale,41,2,5,lv_palette_main(LV_PALETTE_GREY));   /*设置小刻度灰色刻度*/
        lv_meter_set_scale_major_ticks(EM_compass_meter,EM_compass_scale,10,3,10,lv_color_black(),10);         /*设置主刻度*/
        EM_compass_indicat=lv_meter_add_needle_line(EM_compass_meter,EM_compass_scale,2,lv_color_black(),10);  /*添加仪表指针*/
        lv_meter_set_scale_range(EM_compass_meter,EM_compass_scale,0,360,360,-90);                             /*仪表的0起始位置在三点钟方向*/
        
        lv_obj_t*compass_lb=lv_label_create(EM_compass_bg);
//        lv_obj_set_style_text_font(compass_lb,&lv_font_montserrat_20,0);/*设置中文字体,以此为父对象的部件都生效*/
        lv_obj_align_to(compass_lb,EM_compass_meter,LV_ALIGN_OUT_TOP_MID,2,-10);
        lv_label_set_text(compass_lb,"");
        lv_obj_t*compass_name_lb=lv_label_create(EM_bg_obj);
        lv_obj_align_to(compass_name_lb,EM_compass_bg,LV_ALIGN_OUT_TOP_LEFT,10,0);
        lv_label_set_text(compass_name_lb,"指南针:");
      //  lv_meter_set_indicator_end_value()

        EM_compass_switch=lv_switch_create(EM_bg_obj);       /*指南针磁场采集启动开关*/
        lv_obj_align_to(EM_compass_switch,EM_compass_bg,LV_ALIGN_OUT_BOTTOM_LEFT,20,30);
        lv_obj_t* EM_compass_switch_lb=lv_label_create(EM_bg_obj);
        lv_label_set_text(EM_compass_switch_lb,"启动");
        lv_obj_align_to(EM_compass_switch_lb,EM_compass_switch,LV_ALIGN_OUT_TOP_MID,0,0);
        lv_obj_add_event_cb(EM_compass_switch,EM_StartAndWifi_switch_cb,LV_EVENT_VALUE_CHANGED,NULL); /*添加事件回调函数，点击触发,用户数据NULL*/
        
        EM_compass_switch_wifi=lv_switch_create(EM_bg_obj);  /*指南针磁场采集wifi启动开关*/
        lv_obj_align_to(EM_compass_switch_wifi,EM_compass_bg,LV_ALIGN_OUT_BOTTOM_RIGHT,-20,30);
         lv_obj_t* EM_compass_switch_wifi_lb=lv_label_create(EM_bg_obj);
         lv_label_set_text(EM_compass_switch_wifi_lb,"WIFI");
        lv_obj_align_to(EM_compass_switch_wifi_lb,EM_compass_switch_wifi,LV_ALIGN_OUT_TOP_MID,0,0);
        lv_obj_add_event_cb(EM_compass_switch_wifi,EM_StartAndWifi_switch_cb,LV_EVENT_VALUE_CHANGED,NULL); /*添加事件回调函数，点击触发,用户数据NULL*/
        /***********************************指南针**************************/
        
        
        vTaskResume(task_EM_handle); /*恢复EM环境监测任务运行*/

}

void EM_event_cb(lv_event_t*e)
{
    
    lv_event_code_t event_code=lv_event_get_code(e);
    if(event_code==LV_EVENT_PRESSED)
    {
        vTaskResume(task_beep_handle);                                 /*解挂蜂鸣器任务，产生蜂鸣器音效*/
        lv_obj_set_style_bg_img_src(EM_obj,"F:/myicon/红色.bmp",0);    /*设置按钮部件背景图片源*/
    } 
    else
    {
        lv_obj_add_flag(desk_obj,LV_OBJ_FLAG_HIDDEN);
        lv_obj_del_async(desk_obj);
        EM_generate();
    }    
}


/***********************************************************环境监测相关变量、函数定义code_end****************************************************************************/



/**********************************************服务于主界面lowpower低功耗按钮code_start****************************************/
lv_point_t  line_point[ ]={{0,0},{200,0}};/*画点数组放在函数内作为局部变量将会导致显示异常*/
lv_obj_t*lowpwr_sleep_btn;      /*睡眠模式按钮*/
lv_obj_t*lowpwr_stop_btn;       /*停止模式按钮*/
lv_obj_t*lowpwr_stand_btn;      /*待机模式按钮*/
lv_obj_t*lowpwr_bg_obj;         /*低功耗背景父对象*/
uint8_t lcd_light_value=100;/*LCD背光值初始化为100*/
lv_obj_t*lowpwr_bg_light_slider;/*LCD背光滑块*/
lv_obj_t*slider_right_lb;       /*LCD背光值标签*/


void lowpwr_exit_cb(lv_event_t*e)
{

    lv_obj_add_flag(lowpwr_bg_obj,LV_OBJ_FLAG_HIDDEN);/*隐藏低功耗界面*/
    lv_obj_del_async(lowpwr_bg_obj);                  /*异步删除低功耗界面*/
    desk_generate();                                  /*创建桌面*/
}

void lowpwr_bg_light_slider_cb(lv_event_t*e)
{
    int32_t slider_value;
    lv_obj_t*target=lv_event_get_target(e);
    slider_value=lv_slider_get_value(target);
    lcd_light_value=slider_value;/*记录背光值，方便熄屏恢复*/
    lcd_ssd_backlight_set(slider_value);  /*背光调节*/
    lv_label_set_text_fmt(slider_right_lb,"%d%%",slider_value); /*修改显示的背光值*/
}

void lowpwr_sleep_stop_stand_cb(lv_event_t*e)
{
    lv_obj_t*target=lv_event_get_target(e);
    
    if(target==lowpwr_sleep_btn)        /*进入睡眠模式，熄屏*/
    {
        lcd_ssd_backlight_set(0);  /*背光熄屏*/
        
        my_goto_sleepmode();/*进入睡眠模式*/  /*因红外遥控器红外接受头毛刺信号，高频率触发输入捕获中断导致无法进入睡眠模式*/

        lcd_ssd_backlight_set(lcd_light_value);  /*恢复背光*/
    
    }
    else if(target==lowpwr_stop_btn)    /*进入停止模式，熄屏*/
    {
        lcd_ssd_backlight_set(0);  /*背光熄屏*/
        my_goto_stopmode();/*进入停止模式*/
        sys_stm32_clock_init(336, 8, 2, 7);     /* 设置时钟,168Mhz */
		HAL_ResumeTick(); 
        lcd_ssd_backlight_set(lcd_light_value);  /*恢复背光*/    
    }
    else if(target==lowpwr_stand_btn)   /*进入待机模式，熄屏*/
    {
        lcd_ssd_backlight_set(0);  /*背光熄屏*/
        my_goto_standbymode();/*进入待机模式*/
           
    }
}

void low_power_generate(void)/*列表界面产生服务于主界面"低功耗"按钮*/
{
        lowpwr_bg_obj=lv_obj_create(lv_scr_act());
        lv_obj_set_size(lowpwr_bg_obj,760,440);
        lv_obj_center(lowpwr_bg_obj);
        lv_obj_set_style_text_font(lowpwr_bg_obj,&myFont12,0);
        lv_obj_set_style_border_color(lowpwr_bg_obj,lv_color_hex(0x00ff00),LV_STATE_DEFAULT);

       lowpwr_bg_light_slider=lv_slider_create(lowpwr_bg_obj);
       lv_obj_set_size(lowpwr_bg_light_slider,500,20);
       lv_obj_center(lowpwr_bg_light_slider);
       lv_slider_set_mode(lowpwr_bg_light_slider,LV_SLIDER_MODE_RANGE);/*设为范围模式*/
       lv_slider_set_range(lowpwr_bg_light_slider,0,100);/*设置范围10~100，不低于10，为了保证屏幕不熄灭*/
       lv_slider_set_value(lowpwr_bg_light_slider,100,0);/*设置背光滑块的值*/
       lv_obj_t*slider_left_lb=lv_label_create(lowpwr_bg_obj);/*创建背光左边标签*/
       lv_obj_align_to(slider_left_lb,lowpwr_bg_light_slider,LV_ALIGN_OUT_LEFT_MID,-60,0);
       lv_label_set_text(slider_left_lb,"LCD背光");
       slider_right_lb=lv_label_create(lowpwr_bg_obj);/*创建背光值标签*/
       lv_obj_align_to(slider_right_lb,lowpwr_bg_light_slider,LV_ALIGN_OUT_RIGHT_MID,20,0);
       lv_label_set_text_fmt(slider_right_lb,"%d%%",100);
       lv_obj_add_event_cb(lowpwr_bg_light_slider,lowpwr_bg_light_slider_cb,LV_EVENT_VALUE_CHANGED,NULL);/*添加事件回调函数，滑块值改变触发*/



        lowpwr_sleep_btn=lv_btn_create(lowpwr_bg_obj);
        lv_obj_set_size(lowpwr_sleep_btn,150,100);
        lv_obj_align(lowpwr_sleep_btn,LV_ALIGN_CENTER,-250,100);
        lv_obj_set_style_bg_color(lowpwr_sleep_btn,lv_color_hex(0x996600),LV_PART_MAIN);
        lv_obj_t*sleep_lb=lv_label_create(lowpwr_sleep_btn);
         lv_label_set_text(sleep_lb,"睡眠模式");
         lv_obj_center(sleep_lb);
         lv_obj_add_event_cb(lowpwr_sleep_btn,lowpwr_sleep_stop_stand_cb,LV_EVENT_CLICKED,NULL);/*添加事件回调函数，点击触发*/

        lowpwr_stop_btn=lv_btn_create(lowpwr_bg_obj);
        lv_obj_set_size(lowpwr_stop_btn,150,100);
        lv_obj_align(lowpwr_stop_btn,LV_ALIGN_CENTER,0,100);
         lv_obj_set_style_bg_color(lowpwr_stop_btn,lv_color_hex(0x0000ff),LV_PART_MAIN);
         lv_obj_t*stop_lb=lv_label_create(lowpwr_stop_btn);
         lv_label_set_text(stop_lb,"停止模式");
         lv_obj_center(stop_lb);
         lv_obj_add_event_cb(lowpwr_stop_btn,lowpwr_sleep_stop_stand_cb,LV_EVENT_CLICKED,NULL);  /*添加事件回调函数，点击触发*/

         lowpwr_stand_btn=lv_btn_create(lowpwr_bg_obj);
        lv_obj_set_size(lowpwr_stand_btn,150,100);
        lv_obj_align(lowpwr_stand_btn,LV_ALIGN_CENTER,250,100);
         lv_obj_set_style_bg_color(lowpwr_stand_btn,lv_color_hex(0x00ff00),LV_PART_MAIN);
         lv_obj_t*stand_lb=lv_label_create(lowpwr_stand_btn);
         lv_label_set_text(stand_lb,"待机模式");
         lv_obj_center(stand_lb);
         lv_obj_add_event_cb(lowpwr_stand_btn,lowpwr_sleep_stop_stand_cb,LV_EVENT_CLICKED,NULL); /*添加事件回调函数，点击触发*/

        lv_obj_t *line_tittle=lv_line_create(lowpwr_bg_obj);
        lv_line_set_points(line_tittle,line_point,2);
        lv_obj_align_to(line_tittle,lowpwr_bg_obj,LV_ALIGN_TOP_MID,0,60);
        lv_obj_set_style_line_color(line_tittle,lv_color_hex(0x0000ff),LV_PART_MAIN);
        lv_obj_set_style_line_width(line_tittle,1,LV_PART_MAIN);

        lv_obj_t *lb_control_center=lv_label_create(lowpwr_bg_obj);
        lv_label_set_text(lb_control_center,"_control_center_");
        lv_obj_align_to(lb_control_center,line_tittle,LV_ALIGN_OUT_TOP_MID,0,-5);

        lv_obj_t * exit_btn=lv_btn_create(lowpwr_bg_obj);/*创建退出按钮*/
        lv_obj_set_size(exit_btn,60,30);
        lv_obj_align(exit_btn,LV_ALIGN_TOP_RIGHT,-50,50);
        lv_obj_t*exit_btn_lb=lv_label_create(exit_btn);
        lv_obj_center(exit_btn_lb);
        lv_label_set_text(exit_btn_lb," 退出 ");
        lv_obj_add_event_cb(exit_btn,lowpwr_exit_cb,LV_EVENT_CLICKED,NULL);    /*添加事件回调函数，点击触发*/

}

void lowpwr_cion_cb(lv_event_t*e)
{

    lv_event_code_t event_code=lv_event_get_code(e);
    if(event_code==LV_EVENT_PRESSED)
    {
        vTaskResume(task_beep_handle);                                       /*解挂蜂鸣器任务，产生蜂鸣器音效*/
        lv_obj_set_style_bg_img_src(lowpower_obj,"F:/myicon/红色.bmp",0);    /*设置按钮部件背景图片源*/
    } 
    else
    {
        lv_obj_add_flag(desk_obj,LV_OBJ_FLAG_HIDDEN);
        lv_obj_del_async(desk_obj);
        low_power_generate();
    }
}


/******************************************服务于主界面lowpower低功耗按钮code_end********************************************/


/******************************************服务于主界面setting按钮code_start***************************************/

void dropdown_appear(void)/*下拉列表界面产生*/
{
      static uint8_t  setting_enter_num=0;
       lv_obj_add_flag(desk_obj,LV_OBJ_FLAG_HIDDEN);/*隐藏主界面*/

      if(setting_enter_num==0)
      {

        setting_desk_obj=lv_obj_create(lv_scr_act());
        lv_obj_set_width(setting_desk_obj,780);
        lv_obj_set_height(setting_desk_obj,460);
        lv_obj_center(setting_desk_obj);

        lv_obj_t* drowdown_obj=lv_dropdown_create(setting_desk_obj);
        lv_obj_center(setting_desk_obj);

        drodown_btn_exit=lv_btn_create(setting_desk_obj);
        lv_obj_align_to(drodown_btn_exit,setting_desk_obj,LV_ALIGN_BOTTOM_RIGHT,-50,-50);
        lv_obj_t*label_text=lv_label_create(drodown_btn_exit);
        lv_label_set_text(label_text,"EXIT");

        lv_obj_add_event_cb(drodown_btn_exit,event_cb,LV_EVENT_CLICKED,NULL);

         setting_enter_num++;
      }
      else
      {
          lv_obj_clear_flag(setting_desk_obj,LV_OBJ_FLAG_HIDDEN);/*取消隐藏*/
          lv_obj_clear_flag(drodown_btn_exit,LV_OBJ_FLAG_HIDDEN);/*取消隐藏退出按钮*/
      }
}

void dropdown_disappear(void)/*下拉列表界面隐藏*/
{
          lv_obj_add_flag(setting_desk_obj,LV_OBJ_FLAG_HIDDEN);/*隐藏*/
          lv_obj_add_flag(drodown_btn_exit,LV_OBJ_FLAG_HIDDEN);/*隐藏退出按钮*/
          lv_obj_clear_flag(desk_obj,LV_OBJ_FLAG_HIDDEN);/*显示主界面*/
}

/*********************************************************服务于主界面setting按钮code_end*************************************/


/*********************************************************文件管理code_start**************************************************/
lv_obj_t*list_btn;          /*创建列表按钮对象*/
lv_obj_t*file_exit_btn;     /*文件返回（退出）按钮*/
lv_obj_t*memeryS_lb;        /*剩余内存显示标签*/
lv_obj_t*memeryZ_lb;        /*总内存显示标签*/
lv_obj_t*file_list;         /*文件列表对象*/
lv_obj_t*file_back_obj;     /*文件管理界面背景对象*/
lv_obj_t*memeryN_lb;        /*当前磁盘*/
extern SemaphoreHandle_t semphr_file_management_create;     /*文件管理系统创建信号量*/
extern SemaphoreHandle_t semphr_TFfile_management_create;   /*文件管理系统创建信号量*/
extern SemaphoreHandle_t semphr_anyfile_management_create;  /*文件管理系统创建信号量*/
extern SemaphoreHandle_t semphr_anyfile_management_back;    /*文件管理系统创建信号量*/
void file_list_flush(uint8_t * repath);      /*刷新列表*/
lv_obj_t*file_list1;                         /*新文件列表*/

void get_filename_to_buf(char*path,current_dirandfilename_t*buf,uint8_t app);/*公用函数，获取指定目录文件信息到指定缓存*/

/*
 *@brief    显示总内存及剩余内存容量，单位MB
 *@param    memeryS_lb剩余内存标签对象
 *@param    memeryZ_lb总内存标签对象
 *@param    clust空闲簇数量
 *@param    fatfs为FATFS结构体
 *retval    无
 */
void disp_mem(lv_obj_t*memeryS_lb,lv_obj_t*memeryZ_lb,DWORD clust,FATFS fatfs)
{
    uint32_t Z_mem=0;/*总内存*/
    uint32_t S_mem=0;/*剩余内存*/
    uint64_t free_byte=(uint64_t) clust*(fatfs.csize*512);
    uint64_t total_byte=(uint64_t)(fatfs.n_fatent-2)*fatfs.csize*512;
    S_mem=free_byte/(1024*1024);
    Z_mem=total_byte/(1024*1024);
    lv_label_set_text_fmt(memeryS_lb,"剩余内存：  %dMB",S_mem);
    lv_label_set_text_fmt(memeryZ_lb,"总内存：  %dMB",Z_mem);
}

/*
 *@brief    文件后缀名识别
 *@param    文件名字符串
 *retval    返回当前文件名后缀
 */
 fileextension_t file_extension(char* filename)
 {
     uint8_t i=0;
     uint8_t name_len=0;         /*文件名长度*/
     char f_extension[256]={0};  /*存放获取的文件名后缀（逆序：如jpg逆序为gpj）*/
     
    // name_len=sizeof(filename);/*获取文件名长度*/ /*应使用strlen（）*/
     name_len=strlen(filename);
     for(i=0;i<name_len;i++)
     {
         if(filename[name_len-1-i]=='.')
         {
            f_extension[i]='\0' ;/*字符串数组结尾*/
            break;
         }
        f_extension[i]=filename[name_len-1-i];
     }
     //printf("%s\r\n",f_extension);
     if((strcmp(f_extension,"pmb")==0)||(strcmp(f_extension,"PMB")==0))
     {
        return bmp;
     }
     if((strcmp(f_extension,"gnp")==0)||(strcmp(f_extension,"GNP")==0))
     {
        return png;
     }
     if((strcmp(f_extension,"gpj")==0)||(strcmp(f_extension,"GPJ")==0))
     {
        return jpg;
     }
     if((strcmp(f_extension,"gpjs")==0)||(strcmp(f_extension,"GPJS")==0))
     {
        return sjpg;
     }
     if((strcmp(f_extension,"fig")==0)||(strcmp(f_extension,"FIG")==0))
     {
        return gif;
     } 
     if((strcmp(f_extension,"vaw")==0)||(strcmp(f_extension,"VAW")==0))
     {
        return wav;
     } 
     if((strcmp(f_extension,"3pm")==0)||(strcmp(f_extension,"3PM")==0))
     {
        return mp3;
     }      
     if((strcmp(f_extension,"txt")==0)||(strcmp(f_extension,"TXT")==0))
     {
        return txt;
     }
     if((strcmp(f_extension,"c")==0)||(strcmp(f_extension,"C")==0))
     {
        return c;
     }
     if((strcmp(f_extension,"h")==0)||(strcmp(f_extension,"H")==0))
     {
        return h;
     } 
     if((strcmp(f_extension,"s")==0)||(strcmp(f_extension,"S")==0))
     {
        return s;
     }     
     if((strcmp(f_extension,"iva")==0)||(strcmp(f_extension,"IVA")==0))
     {
        return avi;
     }   
     if((strcmp(f_extension,"4pm")==0)||(strcmp(f_extension,"4PM")==0))
     {
        return mp4;
     }      
     return file_default;
 }




/*
 *@brief      文件管理事件回调函数
 *@param      无
 *@retval     无
 */
static void file_exit_event_cb(lv_event_t*e)
{
    
    if(file_management_struct->dir_layer==1)      /*如果为根目录，则退回主界面*/
    {
        if(file_management_struct->app==1)        /*如果文件管理被文件浏览器占用则执行以下动作，否则无操作*/
        {
            file_management_struct->dir_layer--;      /*目录深度减1*/
            file_management_struct->app=0;            /*标记为无应用打开文件浏览器*/
            Offfilemanagement_Onmain();               /*删除文件管理，然后创建桌面*/
        }   
    }
    else if(file_management_struct->dir_layer==2)
    {
        delete_myfile_list();

        file_list=lv_list_create(file_back_obj);/*创建列表部件*/
        lv_obj_set_size(file_list,400,400);
        lv_obj_align(file_list,LV_ALIGN_LEFT_MID,2,0);
        lv_obj_set_style_text_font(file_list,&myFont12,0);
        lv_list_add_text(file_list,"文件管理");
        lv_label_set_text(memeryN_lb,"当前磁盘： 无 ");
        lv_label_set_text_fmt(memeryS_lb,"剩余内存     %dMB",0);
        lv_label_set_text_fmt(memeryZ_lb,"总内存     %dMB",0);
            uint8_t dir_num=0;
            uint16_t path_len1=0;
            uint16_t path_len2=0;
            dir_num=file_management_struct->dir_layer-2;
            path_len1=strlen(file_management_struct->dir_buf[dir_num]);     /*当前目录名长度*/
            file_management_struct->dir_buf[dir_num][0]='\0';               /*在目录缓存中，消除当前打开的目录名*/
            path_len2=strlen(file_management_struct->dir_path);             /*绝对目录名长度*/
            //--path_len2;/*减多了一个，导致文件管理读取异常*/
            file_management_struct->dir_path[(path_len2-path_len1)]='\0';   /*截断路径，消除当前打开的目录名，准备返回上一级目录*/
            file_management_struct->dir_layer--;      /*目录深度减1*/
        first_flush_file_management();
    }
    else
    {
            uint8_t dir_num=0;
            uint16_t path_len1=0;
            uint16_t path_len2=0;
            dir_num=file_management_struct->dir_layer-2;
            path_len1=strlen(file_management_struct->dir_buf[dir_num]);     /*当前目录名长度*/
            file_management_struct->dir_buf[dir_num][0]='\0';               /*在目录缓存中，消除当前打开的目录名*/
            path_len2=strlen(file_management_struct->dir_path);             /*绝对目录名长度*/
            --path_len2;
            file_management_struct->dir_path[(path_len2-path_len1)]='\0';   /*截断路径，消除当前打开的目录名，准备返回上一级目录*/
            file_management_struct->dir_layer--;      /*目录深度减1*/
            xSemaphoreGive(semphr_anyfile_management_create);
    }
    
}

/*
 *@brief      文件管理事件列表成员事件回调函数
 *@param      无
 *@retval     无
 */
static void file_child_event_cb(lv_event_t*e)
{
    DWORD clust=0;
    uint8_t dir_num=0;
    lv_obj_t * target=lv_event_get_current_target(e);
    char* name=(char*)lv_list_get_btn_text(file_list,target);
    if(lv_obj_is_valid(target)&&lv_obj_is_valid(file_list))
    {
        if((strcmp(name,"extern_Flash"))==0)    /*检查点击的盘符号是否为“0：”外部Flash*/
        {

            FATFS* my_fatfs=(FATFS*)mymalloc(SRAMCCM,sizeof(FATFS));
            
            file_management_struct->dir_layer++;
            dir_num=file_management_struct->dir_layer-2;
            strcat(file_management_struct->dir_buf[dir_num],"0:");     /*将所要打开的目录名进行记录*/
            strcat(file_management_struct->dir_path,"0:");             /*设置当前目录绝对路径*/
            f_getfree("0:",&clust,&my_fatfs);
            disp_mem(memeryS_lb,memeryZ_lb,clust,*my_fatfs);
            lv_label_set_text(memeryN_lb,"当前磁盘： 外部flash\0");  /*外部flash后加\0消除编译乱码*/
            myfree(SRAMCCM,my_fatfs);  /*释放内存*/
            xSemaphoreGive(semphr_file_management_create);
        }
        else if(strcmp(name,"TF_card")==0)    /*检查点击的盘符号是否为“1：”TF卡*/
        {
            FATFS* my_fatfs=(FATFS*)mymalloc(SRAMCCM,sizeof(FATFS));
            
            file_management_struct->dir_layer++;                         /*目录层次加1*/
            dir_num=file_management_struct->dir_layer-2;
            strcat(file_management_struct->dir_buf[dir_num],"1:");     /*将所要打开的目录名进行记录*/
            strcat(file_management_struct->dir_path,"1:");             /*设置当前目录绝对路径*/
            f_getfree("1:",&clust,&my_fatfs);
            disp_mem(memeryS_lb,memeryZ_lb,clust,*my_fatfs);
            lv_label_set_text(memeryN_lb,"当前磁盘： TF卡 ");  /*TF卡后加空格消除编译乱码*/
            myfree(SRAMCCM,my_fatfs);  /*释放内存*/
            xSemaphoreGive(semphr_TFfile_management_create);
        }
        else if((1<file_management_struct->dir_layer)&&(file_management_struct->dir_layer<11))
        {
            file_management_struct->dir_layer++;                         /*目录层次加1*/
            dir_num=file_management_struct->dir_layer-2;
            strcat(file_management_struct->dir_buf[dir_num],name);     /*将所要打开的目录名进行记录*/
            
            strcat(file_management_struct->dir_path,"/");              /*设置当前目录绝对路径*/
            strcat(file_management_struct->dir_path,name);              /*设置当前目录绝对路径*/
            xSemaphoreGive(semphr_anyfile_management_create);
        }
    }
}

/*
 *@brief      文件管理桌面图标事件回调函数
 *@param      无
 *@retval     无
 */
static void file_event_cb(lv_event_t*e)
{
    lv_event_code_t event_code=lv_event_get_code(e);
    if(event_code==LV_EVENT_PRESSED)
    {
        vTaskResume(task_beep_handle); /*解挂蜂鸣器任务，产生蜂鸣器音效*/
        lv_obj_set_style_bg_img_src(file_obj,"F:/myicon/红色.bmp",0);    /*设置按钮部件背景图片源*/
    } 
    else
    {
        /*退回桌面后再次进入，目录深度没有加1，导致文件夹打开异常（无法进入也无法退出，卡在当前，但CPU并未卡死）*/
        
        file_list_generate();
        file_management_struct->dir_layer++;                     /*初始化目录层次为1*/
        file_management_struct->app=1;                 /*当前打开文件浏览器的应用为文件浏览器*/
    }
}

/*
 *@brief      文件管理列表绘制函数
 *@param      无
 *@retval     无
 */
void file_list_generate(void)
{
            uint8_t i=0;
            
            file_management_struct->dir_layer=0;                     /*初始化时目录层次为0*/
            for(i=0;i<10;i++)
            {
                file_management_struct->dir_buf[i][0]='\0';    /*初始化相对目录缓冲*/
            }
            file_management_struct->dir_path[0]='\0';      /*初始化绝对目录缓冲*/
            
                
                lv_obj_add_flag(desk_obj,LV_OBJ_FLAG_HIDDEN);  /*隐藏桌面界面*/
                file_back_obj=lv_obj_create(lv_scr_act());/*创建文件管理背景*/
                lv_obj_set_size(file_back_obj,780,460);
                lv_obj_center(file_back_obj);
                lv_obj_set_style_border_color(file_back_obj,lv_color_hex(0x0000ff),LV_STATE_DEFAULT);
                lv_obj_set_style_shadow_color(file_back_obj,lv_color_hex(0x00ff00),LV_STATE_DEFAULT);
                lv_obj_set_style_shadow_opa(file_back_obj,200,LV_STATE_DEFAULT);

                file_list=lv_list_create(file_back_obj);/*创建列表部件*/
                lv_obj_set_size(file_list,400,400);
                lv_obj_align(file_list,LV_ALIGN_LEFT_MID,2,0);
                lv_obj_set_style_text_font(file_list,&myFont12,0);
                lv_list_add_text(file_list,"文件管理");

                memeryZ_lb=lv_label_create(file_back_obj);
                lv_obj_align(memeryZ_lb,LV_ALIGN_TOP_RIGHT,-80,20);
                lv_obj_set_style_text_font(memeryZ_lb,&myFont12,0);
                lv_label_set_text_fmt(memeryZ_lb,"总内存:     %dMB",0);

                memeryS_lb=lv_label_create(file_back_obj);
                lv_obj_align(memeryS_lb,LV_ALIGN_TOP_RIGHT,-80,60);
                lv_obj_set_style_text_font(memeryS_lb,&myFont12,0);
                lv_label_set_text_fmt(memeryS_lb,"剩余内存     %dMB",0);
                
                memeryN_lb=lv_label_create(file_back_obj);
                lv_obj_align(memeryN_lb,LV_ALIGN_TOP_RIGHT,-80,100);
                lv_obj_set_style_text_font(memeryN_lb,&myFont12,0);
                lv_label_set_text(memeryN_lb,"当前磁盘： ");

                file_exit_btn=lv_btn_create(file_back_obj);
                lv_obj_set_size(file_exit_btn,80,40);
                lv_obj_align(file_exit_btn,LV_ALIGN_BOTTOM_RIGHT,-60,-20);
                lv_obj_t*file_exit_btn_lb=lv_label_create(file_exit_btn);
                lv_obj_center(file_exit_btn_lb);
                lv_obj_set_style_text_font(file_exit_btn_lb,&myFont12,0);
                lv_label_set_text(file_exit_btn_lb,"返回");
                lv_obj_add_event_cb(file_exit_btn,file_exit_event_cb,LV_EVENT_CLICKED,NULL);/*给文件管理“返回”按钮添加事件回调函数*/
                
                first_flush_file_management();/*刷新文件管理列表按钮*/
            
}

/*
 *@biref    删除桌面同时创建文件管理界面
 *@param    无
 *retval    无
 */
void Offmain_Onfilemanagement(void)
{
    lv_obj_add_flag(desk_obj,LV_OBJ_FLAG_HIDDEN);               /*隐藏桌面界面*/
    lv_obj_del_async(desk_obj);                                 /*异步删除桌面界面*/
    file_list_generate();                                        /*产生文件管理界面*/

}

/*
 *@biref    创建桌面同时删除文件管理界面
 *@param    无
 *retval    无
 */
void Offfilemanagement_Onmain(void)
{
    lv_obj_add_flag(file_back_obj,LV_OBJ_FLAG_HIDDEN);           /*隐藏文件管理界面*/
    lv_obj_del_async(file_back_obj);                             /*异步删除文件管理界面*/
    desk_generate();                                             /*创建桌面界面*/    
}

/*
 *@biref    首次刷新文件管理界面：为界面列表添加按钮项（extern_Flash及TF_card）
 *@param    无
 *retval    无
 */
void first_flush_file_management(void)
{
    lv_obj_t* file_child_btn;
 
    file_child_btn=lv_list_add_btn(file_list,LV_SYMBOL_SD_CARD,"extern_Flash");
    lv_obj_add_event_cb(file_child_btn,file_child_event_cb,LV_EVENT_CLICKED,NULL);
    
    file_child_btn=lv_list_add_btn(file_list,LV_SYMBOL_SD_CARD,(const char*)"TF_card");
    lv_obj_add_event_cb(file_child_btn,file_child_event_cb,LV_EVENT_CLICKED,NULL);
}    

/****************text阅读器code_start***********************/
lv_obj_t*text_bg_obj;
lv_obj_t*text_master_lb;/*用于显示text文本*/
lv_obj_t*text_path_lb;  /*文件目录路径标签*/
lv_obj_t*text_master_obj;/*文本显示父容器*/
lv_obj_t*text_flist_bg_obj;/*文本文件列表对象*/
current_dirandfilename_t * text_current_fdirname;/*保存当前文件夹路径及文件夹下的文件名*/

void get_filename_to_buf(char*path,current_dirandfilename_t*buf,uint8_t app);/*获取文件名与路径名等信息放入缓存*/
void text_generate(void); /*文本阅读器界面创建*/

/****************text阅读器code_end***********************/

/*
 *@biref    文件管理列表跳转至文本阅读器
 *@param    e 触发事件类型
 *retval    无
 */
void filemana_goto_textplayer_cb(lv_event_t* e)
{
    taskENTER_CRITICAL();/*进入临界区*/
    lv_obj_add_flag(file_back_obj,LV_OBJ_FLAG_HIDDEN);/*隐藏文件浏览器界面*/
    if(file_management_struct->app==1) /*文件浏览器被文件浏览器app占用*/
    {
        file_management_struct->app=0;/*文件浏览器无其他app占用*/
        file_management_struct->dir_layer=0;/*文件浏览器目录层次设为0*/
        text_generate();/*创建文件阅读器界面*/
    }
    else if(file_management_struct->app==2)/*文件浏览器被文本阅读器app占用*/
    {
        lv_obj_clear_flag(text_bg_obj,LV_OBJ_FLAG_HIDDEN);/*取消隐藏文本阅读器*/
    }
    
    char* file_name;
    lv_obj_t* target=lv_event_get_target(e);/*获取当前列表按下的按钮子对象*/
    file_name=(char*)lv_list_get_btn_text(file_list,target);/*获取按钮文本，既文件名*/
    get_filename_to_buf(file_management_struct->dir_path,text_current_fdirname,1); /*获取指定目录下的文件信息到缓存*/
    text_current_fdirname->current_play_file_num=lv_obj_get_index(target)-1;/*获取索引值放入缓存,*/
    
    if((text_current_fdirname->current_play_file_num)>(text_current_fdirname->file_num-1))  /*如果文件序号大于文件数量减1*/
    {
        text_current_fdirname->current_play_file_num=(text_current_fdirname->file_num-1);/*将文件序号设为文件数量减1*/
    }
    
    if(file_management_struct->app==1) /*文件浏览器被文件浏览器app占用*/
    {

        lv_obj_del_async(file_back_obj);/*异步删除*/
        file_back_obj=NULL;   


    }

    UINT  file_size;/*将要打开文件的尺寸*/
    UINT bt;
    FIL my_fil;
    FILINFO my_fileinfo; 
    char*file_buf;/*文件缓存*/
    
        text_current_fdirname->file_path_for_open[0]='\0';   /*初始化即将打开的文件绝对路径缓存*/
     //   strcat(text_current_fdirname->file_path_for_open,text_current_fdirname->current_dir_path);/*使用此句导致路径拼接错误，无法打开文件*/    
        strcat(text_current_fdirname->file_path_for_open,file_management_struct->dir_path);/*路径拼接*/      
        strcat(text_current_fdirname->file_path_for_open,"/");/*路径拼接*/
        strcat(text_current_fdirname->file_path_for_open,file_name);/*路径拼接*/
       
        
        f_stat((TCHAR*)text_current_fdirname->file_path_for_open,&my_fileinfo);/*获取文件大小*/
        file_size=my_fileinfo.fsize; /*获取文件大小,以字节为单位*/
        file_buf=(char*)lv_mem_alloc(file_size+1);   /*申请内存*/
        
            lv_label_set_text(text_path_lb,(char*)text_current_fdirname->file_path_for_open);   /*显示文件目录路径内容*/

            file_buf[0]='\0';
            f_open(&my_fil,(TCHAR*)text_current_fdirname->file_path_for_open,FA_READ); /*打开文件*/
           
                
                //  f_open(&my_fil,"1:/本机源代码/main.c",FA_READ);       /*前面文件路径名拼接错误导致无法读取,此处直接列取文件名可正常读取*/
            f_read(&my_fil,file_buf,file_size,&bt);/*读文件*/
            file_buf[bt]='\0';/*末尾截断*/
            lv_label_set_text(text_master_lb,file_buf);   /*显示内容*/
                    
            f_close(&my_fil);/*关闭文件*/
            lv_mem_free(file_buf);/*释放内存*/
    
    taskEXIT_CRITICAL();/*退出临界区*/
    
}

/*
 *@biref    文件管理列表跳转至图片播放器
 *@param    e 触发事件类型
 *retval    无
 */
lv_obj_t *picture_curret_openfilename_lb;/*当前播放的图片文件名*/
current_dirandfilename_t * picture_current_fdirname;/*保存当前文件夹路径及文件夹下的文件名*/
lv_obj_t *pictrue_player_obj;      /*png,bmp,jpg图片显示*/
lv_obj_t *gif_picture;             /*gif图片显示*/
lv_obj_t *picture_area;            /*图片显示区域*/
lv_obj_t *picture_bg_obj;           /*图片浏览器背景*/
void picture_generate(void);                   /*图片播放界面创建*/


void filemana_goto_pictrueplayer_cb(lv_event_t* e)
{
    char *file_name;
    uint8_t index_num;/*存放索引值*/
    fileextension_t file_type;/*文件类型变量*/
    lv_obj_t*target=lv_event_get_target(e);
    index_num=lv_obj_get_index(target);/*获取索引值，以确定所要播放的图片为第几个*/
    file_name=(char*)lv_list_get_btn_text(file_list,target);  /*获取列表项文本，文件名*/
    file_type=file_extension(file_name);  /*读取文件后缀名*/
    
   lv_obj_add_flag(file_back_obj,LV_OBJ_FLAG_HIDDEN);/*隐藏文件列表*/
    
    if(file_management_struct->app==1)
    {
        picture_generate();  /*进入图片播放器*/
    }
    
    picture_current_fdirname->file_path_for_open[0]='\0';
    strcat(picture_current_fdirname->file_path_for_open,file_management_struct->dir_path);/*文件路径拼接*/
    strcat(picture_current_fdirname->file_path_for_open,"/");/*文件路径拼接*/
    strcat(picture_current_fdirname->file_path_for_open,file_name);/*文件路径拼接*/    
    
    get_filename_to_buf(file_management_struct->dir_path,picture_current_fdirname,2); /*获取指定目录下的文件信息到缓存*/
    
    if(picture_current_fdirname->file_path_for_open[0]=='0')
    {
        picture_current_fdirname->file_path_for_open[0]='F'; /*磁盘名修改为适配LVGL*/
    }
    else if(picture_current_fdirname->file_path_for_open[0]=='1')
    {
        picture_current_fdirname->file_path_for_open[0]='T'; /*磁盘名修改为适配LVGL*/
    }
   
          if(file_management_struct->app==1)
          {
                lv_obj_del_async(file_back_obj);/*异步删除*/
                file_back_obj=NULL;
                file_management_struct->app=0;/*文件管理无app占用*/
          }
          else if(file_management_struct->app==3)  /*文件管理被图片浏览器app占用*/
          {
               lv_obj_clear_flag(picture_bg_obj,LV_OBJ_FLAG_HIDDEN);   /*取消隐藏图片浏览器*/
          }  
          
        if(file_type==gif) /*将要显示的图片为gif*/
        {
            gif_picture=lv_gif_create(picture_area);              /*gif图片显示对象*/
            lv_obj_center(gif_picture);
            lv_gif_set_src(gif_picture,picture_current_fdirname->file_path_for_open);                     /*图片源指向*/
            lv_label_set_text(picture_curret_openfilename_lb,(char*)picture_current_fdirname->file_path_for_open);
             /*设置标签当前打开文件名*/

            picture_current_fdirname->current_picture_type=1;              /*保存当前显示图片为gif*/

        }
        else
        {
            pictrue_player_obj=lv_img_create(picture_area);                /*bmp,png,jpg图片显示对象*/
            lv_obj_center(pictrue_player_obj);
            lv_img_set_src(pictrue_player_obj,picture_current_fdirname->file_path_for_open);                    /*图片源指向*/
            lv_label_set_text(picture_curret_openfilename_lb,(char*)picture_current_fdirname->file_path_for_open);
             /*设置标签当前打开文件名*/
            
            picture_current_fdirname->current_picture_type=2;              /*保存当前显示图片为bmp,png,jpg*/

        } 
          picture_current_fdirname->current_play_file_num=index_num-1;/*设置当前播放图片的序号*/
          if((picture_current_fdirname->current_play_file_num)>(picture_current_fdirname->file_num-1)) /*如果文件序号大于文件数量减1*/
          {
              picture_current_fdirname->current_play_file_num=(picture_current_fdirname->file_num-1);/*序号值设为最大*/
          }
}

/*
 *@biref    文件管理列表刷新函数
 *@param    path，字符串指针，文件夹绝对路径
 *retval    无
 */
void file_list_flush(uint8_t * path)                  /*刷新列表*/
{
    taskENTER_CRITICAL();/*进入临界区*/
    lv_obj_t*file_child_btn;
    delete_myfile_list();
    _m_fattester fattester1;

        file_list=lv_list_create(file_back_obj);        /*创建列表部件*/
        lv_obj_set_size(file_list,400,400);
        lv_obj_align(file_list,LV_ALIGN_LEFT_MID,2,0);
        lv_obj_set_style_text_font(file_list,&myFont12,0);
        lv_list_add_text(file_list,"文件管理");

    f_opendir(&fattester1.dir,(const TCHAR *)path);    /*打开绝对路径目录*/
    while(1)
    {
        fattester1.fileinfo.fname[0]='\0'; /*初始化文件名为空*/
        f_readdir(&fattester1.dir,&fattester1.fileinfo);
        
        if(fattester1.fileinfo.fname[0]==0)
        {
            break;  /*列表刷新结束*/
        }
        if((fattester1.fileinfo.fname[0] )== '.')         /* 忽略上级目录 */
        {
            continue;
        }
        if(fattester1.fileinfo.fattrib&AM_DIR)  /*说明此项为目录*/
        {
            
            file_child_btn=lv_list_add_btn(file_list,LV_SYMBOL_DIRECTORY,fattester1.fileinfo.fname);  /*文件夹*/
            lv_obj_add_event_cb(file_child_btn,file_child_event_cb,LV_EVENT_CLICKED,NULL);
        }
        else
        {
            fileextension_t buf;/*存放文件后缀名*/
            buf=file_extension(fattester1.fileinfo.fname);  /*读取文件后缀名*/
            
            if(((buf==bmp)||(buf==png)||(buf==jpg)||(buf==sjpg)||(buf==gif))&&((file_management_struct->app==1)||(file_management_struct->app==3)))       /*图片文件*/
            {
                file_child_btn=lv_list_add_btn(file_list,LV_SYMBOL_IMAGE,fattester1.fileinfo.fname);
                lv_obj_add_event_cb(file_child_btn,filemana_goto_pictrueplayer_cb,LV_EVENT_CLICKED,NULL);  /*添加事件回调函数*/
                
            }
            else if(((buf==wav)||(buf==mp3))&&((file_management_struct->app==1)||(file_management_struct->app==4)))        /*音频文件*/
            {
                file_child_btn=lv_list_add_btn(file_list,LV_SYMBOL_AUDIO,fattester1.fileinfo.fname);
            }
            else if(((buf==avi)||(buf==mp4))&&((file_management_struct->app==1)||(file_management_struct->app==5)))        /*视频文件*/
            {
                file_child_btn=lv_list_add_btn(file_list,LV_SYMBOL_VIDEO,fattester1.fileinfo.fname);
            } 
            else if(((buf==txt)||(buf==c)||(buf==h)||(buf==s))&&((file_management_struct->app==1)||(file_management_struct->app==2)))    /*文本文件*/
            {
                file_child_btn=lv_list_add_btn(file_list,LV_SYMBOL_FILE,fattester1.fileinfo.fname);
                lv_obj_add_event_cb(file_child_btn,filemana_goto_textplayer_cb,LV_EVENT_CLICKED,NULL);  /*添加事件回调函数*/
            }
            else
            {
                file_child_btn=lv_list_add_btn(file_list,LV_SYMBOL_FILE,fattester1.fileinfo.fname);
            }
            
        }
    }
    f_closedir(&fattester1.dir);
    taskEXIT_CRITICAL();/*退出临界区*/
}

/*
 *@biref    删除文件管理列表
 *@param    无
 *retval    无
 */
void delete_myfile_list(void)
{
    lv_obj_add_flag(file_list,LV_OBJ_FLAG_HIDDEN);    /*隐藏文件列表*/
    lv_obj_del_async(file_list);      /*异步删除文件管理列表*/ /*在事件回调函数中删除父对象很可能导致程序卡死*/;                              /*删除文件管理列表*/ /*在事件回调函数中删除父对象很可能导致程序卡死*/
    file_list=NULL;    
}

/*********************************************************文件管理code_end************************************************************************/


/*********************************************************TEXT文本code_start************************************************************************/
 /*
 *text文本阅读
 *实现上一页、下一页文件切换，文件列表浏览、退回桌面按钮
 */

lv_obj_t*text_btn_prv;
lv_obj_t*text_btn_next;

/*
 *@brief 获取指定文件夹的文件名及文件数量放到缓存，并记录当前文件夹路径
 *读文件名放入缓存并记录总图片文件数量（最大记录40个图片文件）
 *@param path文件夹路径名
 *@param buf缓存结构体
 *@param app当前使用的app类型：1为文本阅读器，2为图片浏览器 ，3为音乐播放器
 */
void get_filename_to_buf(char*path,current_dirandfilename_t*buf,uint8_t app)
{
    uint8_t i;
    uint8_t continue_num=0; /*跳过文件夹次数*/
    fileextension_t file_type;  /*文件类型*/
    taskENTER_CRITICAL();       /*进入临界区*/
    FILINFO my_fileinfo; 
    DIR my_dir;
    
    buf->current_dir_path[0]='\0';
    buf->file_num=0;/*录入的文件总数置0*/
    f_opendir(&my_dir,path);        /*打开文件夹*/
    strcat(buf->current_dir_path,path);/*设置当前工作文件夹的目录*/
    for(i=0;i<40;i++)
    {
        
        f_readdir(&my_dir,&my_fileinfo);/*读文件夹*/
        file_type= file_extension(my_fileinfo.fname);                       /*识别文件类型*/
        if(my_fileinfo.fattrib&AM_DIR)
        {
            continue_num++;/*跳过文件夹（目录）次数加1*/
            continue;/*此项为目录，忽略*/
        }
        else if(my_fileinfo.fname[0]==0)
        {
            break;   /*文件夹读到末尾，退出循环*/
        }
        else if(((file_type==txt)||(file_type==c)||(file_type==h)||(file_type==s)) &&(app==1)) /*只记录这类文件*/  /*当前app类型为文本阅读器*/
        {
            buf->current_filename_buf[i-continue_num][0]='\0';
            strcat(buf->current_filename_buf[i-continue_num],my_fileinfo.fname);/*将读取到的文件名拼接到缓存*/
            buf->file_num++;                                       /*录入的文件总数加1*/
        }
        else if(((file_type==bmp)||(file_type==png)||(file_type==jpg)||(file_type==gif)||(file_type==sjpg)) &&(app==2)) /*只记录这类文件*/  /*当前app类型为图片浏览器*/
        {
            buf->current_filename_buf[i-continue_num][0]='\0';
            strcat(buf->current_filename_buf[i-continue_num],my_fileinfo.fname);/*将读取到的文件名拼接到缓存*/
            buf->file_num++;                                       /*录入的文件总数加1*/
        }
        else if(((file_type==wav)||(file_type==mp3)) &&(app==3))   /*只记录这类文件*/  /*当前app类型为音乐播放器*/
        {
            buf->current_filename_buf[i-continue_num][0]='\0';
            strcat(buf->current_filename_buf[i-continue_num],my_fileinfo.fname);/*将读取到的文件名拼接到缓存*/
            buf->file_num++;                                       /*录入的文件总数加1*/
        }
        else
        {
            continue_num++;/*跳过其他文件次数加1*/
        }
    }
    f_closedir(&my_dir);             /*关闭目录*/
    taskEXIT_CRITICAL();             /*退出临界区*/
}



void text_prv_next_cb(lv_event_t *e)
{
    //  lv_label_set_text(text_master_lb,""); /*清空内容,此句不必要，且浪费CPU算力*/
    
    
    uint8_t num;/*文件数量*/
    UINT  file_size;/*将要打开文件的尺寸*/
    UINT bt;
    FIL my_fil;
    FILINFO my_fileinfo; 
    char*file_buf;/*文件缓存*/
    
    num=text_current_fdirname->file_num;
   if(text_current_fdirname->filelist_and_play_open==0)/*文件列表、播放模式均未打开*/
    {
        lv_obj_t* target=lv_event_get_target(e);
        if(target==text_btn_prv)          /*触发事件的是“上一个”文件按钮*/
        {
            if(text_current_fdirname->current_play_file_num==0)/*如果当前显示的文件序号为0*/
            {
                text_current_fdirname->current_play_file_num=num-1;/*文件总数减1*/
            }
            else 
            {
                text_current_fdirname->current_play_file_num--;/*序号减1*/
            }
        }
        else if(target==text_btn_next)    /*触发事件的是“下一个”文件按钮*/
        {
            if(text_current_fdirname->current_play_file_num>=num-1)/*如果当前显示的文件为末尾序号*/
            {
                text_current_fdirname->current_play_file_num=0;/*当前播放文件序号置0*/
            }
            else 
            {
                text_current_fdirname->current_play_file_num++;/*序号加1*/
            }
        }
        text_current_fdirname->file_path_for_open[0]='\0';
        strcat(text_current_fdirname->file_path_for_open,text_current_fdirname->current_dir_path);/*路径拼接*/
        strcat(text_current_fdirname->file_path_for_open,"/");/*路径拼接*/
        strcat(text_current_fdirname->file_path_for_open,text_current_fdirname->current_filename_buf[text_current_fdirname->current_play_file_num]);/*路径拼接*/
        
        lv_label_set_text(text_path_lb,(char*)text_current_fdirname->file_path_for_open);   /*显示文件目录路径内容*/
        
        f_stat((TCHAR*)text_current_fdirname->file_path_for_open,&my_fileinfo);/*获取文件大小*/
        file_size=my_fileinfo.fsize; /*获取文件大小,以字节为单位*/
        file_buf=(char*)lv_mem_alloc(file_size+1);   /*申请内存*/
        

  
            file_buf[0]='\0';
            if(f_open(&my_fil,(TCHAR*)text_current_fdirname->file_path_for_open,FA_READ)==FR_OK) /*打开文件*/
            {
                if(f_read(&my_fil,file_buf,file_size,&bt)==FR_OK) /*读文件*/
                {
                    file_buf[bt]='\0';/*末尾截断*/
                    lv_label_set_text(text_master_lb,file_buf);   /*显示内容*/
                    
                }
                f_close(&my_fil);/*关闭文件*/
                lv_mem_free(file_buf);/*释放内存*/
            }

     
    }
 }

void text_file_list_cb(lv_event_t*e)
{
    lv_obj_add_flag(text_bg_obj,LV_OBJ_FLAG_HIDDEN);/*隐藏文本阅读*/
    if(file_management_struct->app==0)/*文件浏览器未被app占用*/
    {

        file_list_generate();/*创建文件浏览器界面*/
        file_management_struct->app=2;/*标记文本阅读占用文件浏览器*/
        file_management_struct->dir_layer=1;/*目录层次设为1*/            
    }
    else  if(file_management_struct->app==2)/*文件浏览器已被文本阅读app占用*/
    {
        lv_obj_clear_flag(file_back_obj,LV_OBJ_FLAG_HIDDEN);/*文件浏览器取消隐藏*/
    }

}



void text_player_event_cb(lv_event_t* e)
{


}


 void text_btn_exit_event_cb(lv_event_t*e)
 {
     lv_obj_add_flag(text_bg_obj,LV_OBJ_FLAG_HIDDEN);/*隐藏文本阅读器*/
     lv_obj_del_async(text_bg_obj);                                  
     text_bg_obj=NULL;
     myfree(SRAMIN,text_current_fdirname);  /*释放缓存*/
     if(file_management_struct->app==2)/*文件浏览器被文本阅读器app占用*/
     {
        file_management_struct->app=0;/*清除占用*/
        file_management_struct->dir_layer=0;/*目录层次设为0*/
        lv_obj_del_async(file_back_obj); /*异步删除文件浏览器*/                                 
        file_back_obj=NULL;        
     }
     desk_generate();                                /*显示桌面*/
 }

 void text_generate(void)
 {
     
     uint8_t i=0;
     
     text_current_fdirname=(current_dirandfilename_t *)mymalloc(SRAMIN,sizeof(current_dirandfilename_t)); /*文本阅读器缓存的内存申请*/
     text_current_fdirname->file_num=0;                  /*初始化：文本文件数量初始化为0*/
     text_current_fdirname->current_play_file_num=0;     /*初始化当前打开的文件序号为第0个*/
     text_current_fdirname->file_path_for_open[0]='\0';  /*初始化待打开文件的绝对路径缓存*/
     text_current_fdirname->current_dir_path[0]='\0' ;   /*初始化路径缓存*/
     text_current_fdirname->filelist_and_play_open=0;    /*未进入文件列表，未进入显示、播放模式*/
     
     for(i=0;i<40;i++)
     {
        text_current_fdirname->current_filename_buf[i][0]='\0'; /*初始化缓存*/
     }
     
     text_bg_obj=lv_obj_create(lv_scr_act());   /*创建背景对象*/
     lv_obj_set_size(text_bg_obj,800,480);      /*设置背景大小*/

     text_master_obj=lv_obj_create(text_bg_obj); /*创建文本显示区域容器*/
     lv_obj_set_size(text_master_obj,740,300);
     lv_obj_align(text_master_obj,LV_ALIGN_TOP_MID,0,85);
     lv_obj_set_scrollbar_mode(text_master_obj,LV_SCROLLBAR_MODE_AUTO);  /*内容超出部分支持滚动条*/
     lv_obj_set_scroll_dir(text_master_obj,LV_DIR_VER);
     
     text_master_lb=lv_label_create(text_master_obj);
     lv_obj_set_style_text_font(text_master_lb,&myFont12,0);      /*设置中文字体*/
     lv_obj_set_width(text_master_lb,700);
     lv_obj_set_height(text_master_lb,LV_SIZE_CONTENT);           /*高度随内容变化*/
     lv_label_set_long_mode(text_master_lb,LV_LABEL_LONG_WRAP);   /*自动换行*/

     lv_obj_t*text_lb=lv_label_create(text_bg_obj);
     lv_obj_set_style_text_font(text_lb,&myFont12,0);             /*设置中文字体*/
     lv_label_set_text(text_lb,"文件路径:");
     lv_obj_set_size(text_lb,80,30);
     lv_obj_align(text_lb,LV_ALIGN_TOP_LEFT,30,0);
                                                                  /*文件路径标签*/
     text_path_lb=lv_label_create(text_bg_obj);
     lv_obj_set_style_text_font(text_path_lb,&myFont12,0);             /*设置中文字体*/
     lv_label_set_text(text_path_lb,"请打开文本文件");
     lv_obj_set_size(text_path_lb,640,30);
     lv_obj_align(text_path_lb,LV_ALIGN_TOP_LEFT,110,0);     

    lv_obj_t* text_btn_exit=lv_btn_create(text_bg_obj);           /*创建退出按钮*/
    lv_obj_set_size(text_btn_exit,60,30);
    lv_obj_align(text_btn_exit,LV_ALIGN_BOTTOM_RIGHT,-20,-10);
    lv_obj_t*text_btn_exit_lb=lv_label_create(text_btn_exit) ;    /*创建退出按钮标签*/
    lv_obj_set_style_text_font(text_btn_exit_lb,&myFont12,0);     /*设置中文字体*/
    lv_label_set_text(text_btn_exit_lb," 退出 ");
    lv_obj_center(text_btn_exit_lb);
    lv_obj_add_event_cb(text_btn_exit,text_btn_exit_event_cb,LV_EVENT_CLICKED,NULL);/*点击按钮触发事件*/

    lv_obj_t*text_btn_file_list=lv_btn_create(text_bg_obj);             /*创建文件列表菜单*/
    lv_obj_set_size(text_btn_file_list,60,30);
    lv_obj_align(text_btn_file_list,LV_ALIGN_BOTTOM_MID,-240,-10);
    lv_obj_t*text_btn_file_list_lb=lv_label_create(text_btn_file_list) ;/*创建文件列表按钮标签*/
    lv_label_set_text(text_btn_file_list_lb,LV_SYMBOL_LIST);
    lv_obj_center(text_btn_file_list_lb);
    lv_obj_add_event_cb(text_btn_file_list,text_file_list_cb,LV_EVENT_CLICKED,NULL);    /*点击按钮触发事件*/
    
    lv_obj_t*text_btn_player=lv_btn_create(text_bg_obj);             /*创建文本浏览器播放按钮*/
    lv_obj_set_size(text_btn_player,60,30);
    lv_obj_align(text_btn_player,LV_ALIGN_BOTTOM_MID,0,-10);
    lv_obj_t*text_btn_player_lb=lv_label_create(text_btn_player) ;   /*创建文本浏览器播放按钮标签*/
    lv_label_set_text(text_btn_player_lb,LV_SYMBOL_PAUSE);
    lv_obj_center(text_btn_player_lb);
//    lv_obj_add_event_cb(text_btn_player,text_player_event_cb,LV_EVENT_CLICKED,NULL);    /*点击按钮触发事件*/

    text_btn_prv=lv_btn_create(text_bg_obj);      /*创建上一个文件浏览*/
    lv_obj_set_size(text_btn_prv,60,30);
    lv_obj_align(text_btn_prv,LV_ALIGN_BOTTOM_MID,-120,-10);
    lv_obj_t*text_btn_prv_lb=lv_label_create(text_btn_prv) ;/*创建上一个文件浏览标签*/
    lv_label_set_text(text_btn_prv_lb,LV_SYMBOL_PREV);
    lv_obj_center(text_btn_prv_lb);
    lv_obj_add_event_cb(text_btn_prv,text_prv_next_cb,LV_EVENT_CLICKED,NULL);    /*点击按钮触发事件*/

    text_btn_next=lv_btn_create(text_bg_obj);        /*创建下一个文件浏览*/
    lv_obj_set_size(text_btn_next,60,30);
    lv_obj_align(text_btn_next,LV_ALIGN_BOTTOM_MID,120,-10);
    lv_obj_t*text_btn_next_lb=lv_label_create(text_btn_next) ;/*创建下一个文件浏览标签*/
    lv_label_set_text(text_btn_next_lb,LV_SYMBOL_NEXT);
    lv_obj_center(text_btn_next_lb);
    lv_obj_add_event_cb(text_btn_next,text_prv_next_cb,LV_EVENT_CLICKED,NULL);    /*点击按钮触发事件*/


 }

 void text_event_cb(lv_event_t*e)
 {
     lv_event_code_t event_code=lv_event_get_code(e);
    if(event_code==LV_EVENT_PRESSED)
    {
        vTaskResume(task_beep_handle); /*解挂蜂鸣器任务，产生蜂鸣器音效*/
        lv_obj_set_style_bg_img_src(text_obj,"F:/myicon/红色.bmp",0);    /*设置按钮部件背景图片源*/
    } 
    else
    {
         lv_obj_add_flag(desk_obj,LV_OBJ_FLAG_HIDDEN);  /*隐藏桌面*/
         lv_obj_del_async(desk_obj);                    /*异步删除桌面对象*/
         desk_obj=NULL;
         text_generate();                               /*文本阅读器界面产生*/
         get_filename_to_buf("1:",text_current_fdirname,1);/*首次进入文本阅读器时读取指定文件夹内容到缓存*/        
    }
 }



/*********************************************************TEXT文本code_end************************************************************************/

 
/*********************************************************音乐播放器code_start************************************************************************/

/*
 *音乐播放器界面产生
 *实现功能：音量调节，上一首歌，下一首歌，暂停，进入音乐文件浏览
 */
 lv_obj_t*music_bg_obj;
 lv_obj_t*music_exit_btn;
 lv_obj_t* ms2_obj_lb;/*文件路径标签*/
 lv_obj_t*btn_cycle_sigle;/*单曲循环、全局循环按钮*/
 lv_obj_t*btn_cycle_sigle_lb;/*单曲循环、全局循环按钮标签*/
 lv_obj_t*music_btn_last; /*上一首按钮*/
 lv_obj_t*music_btn_next; /*下一首按钮*/
 lv_obj_t*music_file_list;/*音乐文件列表*/
 lv_obj_t * f_menu_btn;   /*音乐文件列表菜单按钮*/
 music_filename_buf_operate *music_file_operate;/*音乐文件操作结构体*/
 
 lv_obj_t*btn_play_lb;
 lv_obj_t*music_bar1;            /*音乐播放进度条*/
 lv_obj_t*music_bar1_leftnum;    /*进度条左边数字*/
 lv_obj_t*music_bar1_rightnum;   /*进度条右边数字*/
 lv_obj_t*music_slider2_downnum; /*音量左边数据*/
 lv_obj_t*music_slider2_topnum;  /*音量右边数据*/
 
lv_obj_t*music_audioformat_lb;       /*音频格式*/
lv_obj_t*music_nchannels_lb;         /*声道数量*/
lv_obj_t*music_datasize_lb;          /*音频数据大小*/
lv_obj_t*music_bitrate_lb;           /*比特率*/
lv_obj_t*music_samplerate_lb;        /*采样率*/
lv_obj_t*music_bps_lb;               /*采样位数*/

extern uint8_t music_notify;/*用来通知音乐任务待刷新的缓冲区标编号，此变量在lv_FreeRTOS_demos.c中定义*/

void  music_play_circular(lv_event_t*e)
{
    if(music_opera_struct.music_mode==0)/*如果单曲循环*/
    {
        lv_label_set_text(btn_cycle_sigle_lb,"循环");/*全局循环*/
        music_opera_struct.music_mode=1;/*标记为全局循环*/
    }
    else if(music_opera_struct.music_mode==1)/*如果全局循环*/
    {
        lv_label_set_text(btn_cycle_sigle_lb,"单曲");/*单曲循环*/
        music_opera_struct.music_mode=0;/*标记为单曲循环*/
    }
}

/*
 *@brief 全局循环播放
 */
void mylv_music_play_circular(void)
{
    taskENTER_CRITICAL();       /*进入临界区*/
    wav_pause();                /*暂停音乐*/
    music_notify=0;             /*标记当前无缓存需要填充*/
    music_close_last_file();    /*关闭上次打开的文件*/


        if(music_file_operate->current_play_file_num==music_file_operate->file_num-1)  /*如果当前播放歌曲序号为末尾序号*/
        {
            music_file_operate->current_play_file_num=0;/*将序号移至开头0*/
        }
        else /*序号不为末尾，则加1*/
        {
            music_file_operate->current_play_file_num++;
        }     
        
    music_file_operate->file_path_for_open[0]='\0';                   /*初始化路径缓存*/
    strcat(music_file_operate->file_path_for_open,MUSIC_PATH_DEFUALT);/*拼接路径*/
    strcat(music_file_operate->file_path_for_open,"/");               /*拼接路径*/
    strcat(music_file_operate->file_path_for_open,music_file_operate->current_filename_buf[music_file_operate->current_play_file_num]);/*拼接路径*/
    lv_label_set_text(ms2_obj_lb,music_file_operate->file_path_for_open);
        
    wav_get_fmt_info(music_file_operate->file_path_for_open);         /*获取音频文件信息*/
    music_config_I2S_DMA();                                           /*根据音频文件信息初始化IIS、DMA*/        
    music_opera_struct.pause_play=1;    /*标记正在播放*/
    es8388_adda_cfg(1, 0);              /* 开启DAC关闭ADC */
    es8388_output_cfg(1, 1);            /* 开启DAC选择通道输出 */  
    es8388_spkvol_set(g_wav_info_struct.music_current_sound);         /* 恢复喇叭音量*/
    taskEXIT_CRITICAL();                /*退出临界区*/       
}

/*
 *@brief 切换歌曲，切换上一曲、下一曲
 */
void music_prv_next_cb(lv_event_t*e)
{
    
    lv_obj_t*target=lv_event_get_target(e);   /*获取列表成员对象*/
 
        taskENTER_CRITICAL();       /*进入临界区*/
        wav_pause();                /*暂停音乐*/
        music_notify=0;             /*标记当前无缓存需要填充*/
        music_close_last_file();    /*关闭上次打开的文件*/
        
        if(target==music_btn_last) /*上一首按钮按下*/
        {
            if(music_file_operate->current_play_file_num==0)  /*如果当前播放歌曲序号为0*/
            {
                music_file_operate->current_play_file_num=music_file_operate->file_num-1;/*将序号移至末尾*/
            }
            else /*序号不为0，则减1*/
            {
                music_file_operate->current_play_file_num--;
            }
        }
        else if(target==music_btn_next) /*下一首按钮按下*/
        {
            if(music_file_operate->current_play_file_num==music_file_operate->file_num-1)  /*如果当前播放歌曲序号为末尾序号*/
            {
                music_file_operate->current_play_file_num=0;/*将序号移至开头0*/
            }
            else /*序号不为末尾，则加1*/
            {
                music_file_operate->current_play_file_num++;
            }        
        
    }

    music_file_operate->file_path_for_open[0]='\0';                   /*初始化路径缓存*/
    strcat(music_file_operate->file_path_for_open,MUSIC_PATH_DEFUALT);/*拼接路径*/
    strcat(music_file_operate->file_path_for_open,"/");               /*拼接路径*/
    strcat(music_file_operate->file_path_for_open,music_file_operate->current_filename_buf[music_file_operate->current_play_file_num]);/*拼接路径*/
    lv_label_set_text(ms2_obj_lb,music_file_operate->file_path_for_open);
    
    wav_get_fmt_info(music_file_operate->file_path_for_open);         /*获取音频文件信息*/
    music_config_I2S_DMA();                                           /*根据音频文件信息初始化IIS、DMA*/        
    music_opera_struct.pause_play=1;    /*标记正在播放*/
    es8388_adda_cfg(1, 0);              /* 开启DAC关闭ADC */
    es8388_output_cfg(1, 1);            /* 开启DAC选择通道输出 */  
    es8388_spkvol_set(g_wav_info_struct.music_current_sound);         /* 恢复喇叭音量*/
    taskEXIT_CRITICAL();                /*退出临界区*/    

}

void music_filelist_child_cb(lv_event_t*e)
{
    taskENTER_CRITICAL();       /*进入临界区*/
    wav_pause();                /*暂停音乐*/
    music_notify=0;             /*标记当前无缓存需要填充*/
    music_close_last_file();    /*关闭上次打开的文件*/
    
    uint32_t index_num=0;                     /*文件列表成员索引号，索引号从0开始*/
    lv_obj_t*target=lv_event_get_target(e);   /*获取列表成员对象*/
    index_num=lv_obj_get_index(target);       /*获取索引号*/
    music_file_operate->current_play_file_num=index_num;/*标记当前播放音频文件的序号*/
    music_file_operate->file_path_for_open[0]='\0';                   /*初始化路径缓存*/
    strcat(music_file_operate->file_path_for_open,MUSIC_PATH_DEFUALT);/*拼接路径*/
    strcat(music_file_operate->file_path_for_open,"/");               /*拼接路径*/
    strcat(music_file_operate->file_path_for_open,music_file_operate->current_filename_buf[index_num]);/*拼接路径*/
    lv_label_set_text(ms2_obj_lb,music_file_operate->file_path_for_open);/*显示路径名*/
    
    wav_get_fmt_info(music_file_operate->file_path_for_open);         /*获取音频文件信息*/
    music_config_I2S_DMA();                                           /*根据音频文件信息初始化IIS、DMA*/        
    music_opera_struct.pause_play=1; 
    es8388_adda_cfg(1, 0);              /* 开启DAC关闭ADC */
    es8388_output_cfg(1, 1);            /* 开启DAC选择通道输出 */  
    es8388_spkvol_set(g_wav_info_struct.music_current_sound);         /* 恢复喇叭音量*/
    taskEXIT_CRITICAL();             /*退出临界区*/
//    xTaskNotify(task_music_handle,1,eSetValueWithOverwrite);/*发送恢复播放任务通知*/
}




/*
 *@brief 刷新音乐文件列表
 *@param path音乐文件夹路径名
 *@retval 无
 */
void flush_music_file_list(char*path)
{
    taskENTER_CRITICAL();/*进入临界区*/
    uint8_t i=0;
    music_file_operate->file_num=0;/*文件名数量设为0*/
    lv_obj_t*file_child_btn;
    DIR  music_dir;
    FILINFO   music_fileinfo;
     for(i=0;i<40;i++)
    {
        music_file_operate->current_filename_buf[i][0]='\0';
    }
    f_opendir(&music_dir,(const TCHAR *)path);    /*打开绝对路径目录*/
    while(1)
    {
        music_fileinfo.fname[0]='\0'; /*初始化文件名为空*/
        f_readdir(&music_dir,&music_fileinfo);
        
        if(music_fileinfo.fname[0]==0)
        {
            break;  /*列表刷新结束*/
        }
        if((music_fileinfo.fname[0] )== '.')         /* 忽略上级目录 */
        {
            continue;/*跳过*/
        }
        if(music_fileinfo.fattrib&AM_DIR)  /*说明此项为目录*/
        {
           continue;/*跳过*/
        }
        else
        {
            fileextension_t buf;/*存放文件后缀名*/
            buf=file_extension(music_fileinfo.fname);  /*读取文件后缀名*/
            
            if(buf==wav)        /*wav音频文件*/
            {
                file_child_btn=lv_list_add_btn(music_file_list,LV_SYMBOL_AUDIO,music_fileinfo.fname);
                lv_obj_set_style_text_font(file_child_btn,&myFont12,0); /*设置中文字体*/
                lv_obj_add_event_cb(file_child_btn,music_filelist_child_cb,LV_EVENT_CLICKED,NULL);
                
                music_file_operate->file_num++;/*文件名数量加1*/
                strcat(music_file_operate->current_filename_buf[music_file_operate->file_num-1],music_fileinfo.fname); /*保存文件名*/
            }

        }
    }
    f_closedir(&music_dir);
    taskEXIT_CRITICAL();/*退出临界区*/    

}

/*
 *@brief设置当前音乐已播放时间，同时设置进度条的值
 *@param wav_struct为音频信息结构体
 */
 void music_set_current_time(music_operate_str wav_struct1 ,__wavctrl  wav_struct2)
 {
     uint16_t second;/*秒数*/
     second= (wav_struct1.buf_changed_num*16*1024*8)/wav_struct2.bitrate; /*获得已播放的秒数*/
     lv_label_set_text_fmt(music_bar1_leftnum,"%d:%d",(second/60),(second%60));                     /*显示分钟、秒数*/
     lv_bar_set_value(music_bar1,second,LV_ANIM_OFF);   /*设置进度条的值,且使用动画*/
     if(wav_struct1.pause_play)/*目前为播放模式*/
     {
        lv_label_set_text(btn_play_lb,LV_SYMBOL_PLAY);
     }
     else
     {
        lv_label_set_text(btn_play_lb,LV_SYMBOL_PAUSE);
     }
 }
 
 void music_set_info_lb(__wavctrl wav_struct)
 {
     if(wav_struct.audioformat==0x01)/*线性PCM*/
     {
        lv_label_set_text(music_audioformat_lb,"音频格式: 线性PCM");                                /*音频格式*/
     }
     else
     {
        lv_label_set_text(music_audioformat_lb,"音频格式: 无法识别");                                /*音频格式*/
     }
        lv_label_set_text_fmt(music_nchannels_lb,"声道数量: %d",wav_struct.nchannels);              /*声道数量*/
        lv_label_set_text_fmt(music_datasize_lb,"音频数据大小: %dKB",(wav_struct.datasize/1024));   /*音频数据大小*/
        lv_label_set_text_fmt(music_bitrate_lb,"比特率: %dbit/S",wav_struct.bitrate);             /*比特率*/
        lv_label_set_text_fmt(music_samplerate_lb,"采样率: %d/S",wav_struct.samplerate);       /*采样率*/
        lv_label_set_text_fmt(music_bps_lb,"采样位数: %d",wav_struct.bps);                     /*采样位数*/ 
        lv_label_set_text_fmt(music_bar1_rightnum,"%d:%d",((wav_struct.datasize*8/wav_struct.bitrate)/60),((wav_struct.datasize*8/wav_struct.bitrate)%60));  
        /*音频总时长*/
        lv_bar_set_range(music_bar1,0,wav_struct.totsec);/*设置进度条范围,(wav_struct.buf_changed_num*16*1024*8)/wav_struct.bitrate,
                                                           最大值用这个公式导致进度条无显示，原因：因形参数据类型与传参不匹配*/
        
 }

 void music_filelist_btn_cb(lv_event_t*e)
 {
    if(music_file_operate->filelist_play)  /*如果文件列表已打开*/
    {
        music_file_operate->filelist_play=0;
        lv_obj_add_flag(music_file_list,LV_OBJ_FLAG_HIDDEN);/*隐藏文件列表*/
    }
    else
    {   music_file_operate->filelist_play=1;
        lv_obj_clear_flag(music_file_list,LV_OBJ_FLAG_HIDDEN); /*显示已隐藏的文件列表*/
    }
 
 }     
 
/*
 *@brief音量调节
 */ 
 void music_sound_event_cb(lv_event_t* e)
 {
      uint16_t val;
      lv_obj_t*target=lv_event_get_target(e);/*获取当前触发事件的对象*/
      val= lv_slider_get_value(target);      /*获取当前值*/
      es8388_spkvol_set(val);                /* 设置喇叭音量 */
      g_wav_info_struct.music_current_sound=val;/*记录当前音量*/
      val= val*(100/33);  /*es8388音量范围0~33*/
      if(val==99)
      {
            val=100;
      }
      lv_label_set_text_fmt(music_slider2_topnum,"%d%%",val);
 }
 
void music_play_event_cb(lv_event_t *e)
{
    static uint8_t enter_num=0;

    if(enter_num==0)  /*上一次处于暂停播放状态*/
    {
        xTaskNotify(task_music_handle,1,eSetValueWithOverwrite);/*发送恢复播放任务通知*/
        enter_num=1; /*状态标记设为正在播放*/
    }
    else if(enter_num==1) /*上一次处于播放状态*/
    {
        wav_pause();  /*暂停播放音乐*/
        enter_num=0;  /*状态标记设为暂停播放*/
    }
    

}


 
void music_generate(void)
{
    uint8_t i=0; 
    music_buf_two=(char*)mymalloc(SRAMIN,(16*1024));  /*申请内存*/
       /*为音频文件操作结构体申请内存*/
    music_file_operate=(music_filename_buf_operate *)mymalloc(SRAMIN,sizeof(music_filename_buf_operate)); /*为音频文件操作结构体申请内存*/
    music_file_operate->current_play_file_num=0;/*当前播放文件序号为0*/
    music_file_operate->filelist_play=0;/*标记音乐文件列表已关闭*/
    music_file_operate->file_num=0;/*文件数量为0*/
    music_file_operate->file_path_for_open[0]='\0';/*初始化文件路径缓存*/
    for(i=0;i<40;i++)
    {
        music_file_operate->current_filename_buf[i][0]='\0';/*初始化文件路径缓存*/
    }
    
        music_bg_obj=lv_obj_create(lv_scr_act());
        lv_obj_set_size(music_bg_obj,800,480);
        lv_obj_align(music_bg_obj,LV_ALIGN_BOTTOM_MID,0,0);
    
        music_file_list=lv_list_create(music_bg_obj);/*创建列表部件*/
        lv_obj_set_size(music_file_list,260,300);
        lv_obj_align(music_file_list,LV_ALIGN_RIGHT_MID,-100,-40);    
        
        flush_music_file_list(MUSIC_PATH_DEFUALT);   /*刷新音频文件列表*/
        lv_obj_add_flag(music_file_list,LV_OBJ_FLAG_HIDDEN);    /*隐藏音频文件列表*/
        
    
        music_audioformat_lb=lv_label_create(music_bg_obj);      /*音频格式*/
        lv_obj_set_style_text_font(music_audioformat_lb,&myFont12,0); /*设置中文字体*/
        lv_obj_align(music_audioformat_lb,LV_ALIGN_TOP_LEFT,70,90);
        lv_label_set_text_fmt(music_audioformat_lb,"音频格式: %s"," 无 ");
    
        music_nchannels_lb=lv_label_create(music_bg_obj);         /*声道数量*/
        lv_obj_set_style_text_font(music_nchannels_lb,&myFont12,0); /*设置中文字体*/
        lv_obj_align(music_nchannels_lb,LV_ALIGN_TOP_LEFT,70,120);
        lv_label_set_text_fmt(music_nchannels_lb,"声道数量: %d",0);

        music_datasize_lb=lv_label_create(music_bg_obj);            /*音频数据大小*/
        lv_obj_set_style_text_font(music_datasize_lb,&myFont12,0); /*设置中文字体*/
         lv_obj_align(music_datasize_lb,LV_ALIGN_TOP_LEFT,70,150);
        lv_label_set_text_fmt(music_datasize_lb,"音频数据大小: %dKB",0);

        music_bitrate_lb=lv_label_create(music_bg_obj);              /*比特率*/
        lv_obj_set_style_text_font(music_bitrate_lb,&myFont12,0); /*设置中文字体*/
        lv_obj_align(music_bitrate_lb,LV_ALIGN_TOP_LEFT,70,180);
        lv_label_set_text_fmt(music_bitrate_lb,"比特率: %d",0);

        music_samplerate_lb=lv_label_create(music_bg_obj);       /*采样率*/
        lv_obj_set_style_text_font(music_samplerate_lb,&myFont12,0); /*设置中文字体*/
         lv_obj_align(music_samplerate_lb,LV_ALIGN_TOP_LEFT,70,210);
        lv_label_set_text_fmt(music_samplerate_lb,"采样率: %d",0);

        music_bps_lb=lv_label_create(music_bg_obj);                  /*采样位数*/
        lv_obj_set_style_text_font(music_bps_lb,&myFont12,0); /*设置中文字体*/
        lv_obj_align(music_bps_lb,LV_ALIGN_TOP_LEFT,70,240);
        lv_label_set_text_fmt(music_bps_lb,"采样位数: %d",0);    

        lv_obj_t* ms1_obj_lb=lv_label_create(music_bg_obj); /*文件路径1*/
        lv_obj_set_style_text_font(ms1_obj_lb,&myFont12,0); /*设置中文字体*/
        lv_obj_align(ms1_obj_lb,LV_ALIGN_TOP_LEFT,70,10);
        lv_label_set_text(ms1_obj_lb,"文件路径:");
        
        ms2_obj_lb=lv_label_create(music_bg_obj); /*文件路径2*/
        lv_obj_set_style_text_font(ms2_obj_lb,&myFont12,0); /*设置中文字体*/
        lv_obj_align(ms2_obj_lb,LV_ALIGN_TOP_LEFT,140,10);
        lv_label_set_text(ms2_obj_lb,"1:/MUSIC/这条街.wav");

        music_exit_btn=lv_btn_create(music_bg_obj);     /*退出音乐播放界面按钮*/
        lv_obj_set_style_bg_opa(music_exit_btn,255,LV_PART_MAIN);
        lv_obj_set_size(music_exit_btn,60,30);
        lv_obj_align(music_exit_btn,LV_ALIGN_BOTTOM_RIGHT,-40,-20);
        lv_obj_add_event_cb(music_exit_btn,music_event_cb,LV_EVENT_CLICKED,NULL);

        lv_obj_t*exit_btn_lb=lv_label_create(music_exit_btn);
        lv_obj_set_style_text_font(exit_btn_lb,&myFont12,0); /*设置中文字体*/
        lv_label_set_text(exit_btn_lb," 退出 ");
        lv_obj_center(exit_btn_lb);

        music_bar1=lv_bar_create(music_bg_obj);     /*创建播放进度条*/
        lv_obj_set_style_bg_color(music_bar1,lv_color_hex(0xff0000),LV_PART_INDICATOR|LV_STATE_DEFAULT);  /*设置指示器为红色，默认状态下生效*/
        lv_bar_set_mode(music_bar1,LV_BAR_MODE_RANGE);  /*未设置范围模式，其他地方调用lv_bar_set_range依然生效*/
        lv_obj_set_size(music_bar1,600,5);
        lv_obj_align(music_bar1,LV_ALIGN_BOTTOM_MID,0,-70);

        music_bar1_leftnum=lv_label_create(music_bg_obj); /*创建进度条左边数字*/
        lv_label_set_text_fmt(music_bar1_leftnum,"%d : %d",0,0);
        lv_obj_align_to(music_bar1_leftnum,music_bar1,LV_ALIGN_OUT_LEFT_MID,-20,0);

        music_bar1_rightnum=lv_label_create(music_bg_obj); /*创建进度条右边数字*/
        lv_label_set_text_fmt(music_bar1_rightnum,"%d : %d",0,0);
        lv_obj_align_to(music_bar1_rightnum,music_bar1,LV_ALIGN_OUT_RIGHT_MID,20,0);

        lv_obj_t*music_slider2=lv_slider_create(music_bg_obj);     /*创建播放音量设置滚动条*/
        lv_obj_set_size(music_slider2,200,5);/*设置滚动条大小*/
        lv_slider_set_range(music_slider2,0,33);/*设置滑块的值范围：0~33*/
        lv_obj_add_event_cb(music_slider2,music_sound_event_cb,LV_EVENT_VALUE_CHANGED,NULL);/*添加事件回调函数，值改变触发*/
        lv_obj_add_flag(music_slider2,LV_OBJ_FLAG_CLICKABLE);/*禁用点击触发*/  
        lv_slider_set_value(music_slider2,20,LV_ANIM_OFF);   /*设置当前值*/
        lv_obj_align(music_slider2,LV_ALIGN_BOTTOM_LEFT,50,-30);
        lv_obj_set_style_bg_opa(music_slider2,0,LV_PART_KNOB);
      

        music_slider2_downnum=lv_label_create(music_bg_obj); /*创建音量滚动条下边数字*/
        lv_label_set_text(music_slider2_downnum,LV_SYMBOL_VOLUME_MAX);
        lv_obj_align_to(music_slider2_downnum,music_slider2,LV_ALIGN_OUT_LEFT_MID,0,0);

        music_slider2_topnum=lv_label_create(music_bg_obj); /*创建音量滚动条右上数字*/
        lv_label_set_text_fmt(music_slider2_topnum,"%d%%",33);                /*设置音量数值*/
        lv_label_set_recolor(music_slider2,true);
        lv_obj_align_to(music_slider2_topnum,music_slider2, LV_ALIGN_OUT_RIGHT_MID,0,0);



        lv_obj_t*btn_play=lv_btn_create(music_bg_obj);              /*创建播放、暂停按钮*/
        lv_obj_set_style_bg_opa(btn_play,255,LV_PART_MAIN);
        lv_obj_set_size(btn_play,30,30);
        lv_obj_align(btn_play,LV_ALIGN_BOTTOM_MID,0,-20);
        btn_play_lb=lv_label_create(btn_play);
        lv_obj_center(btn_play_lb);
        lv_label_set_text(btn_play_lb,LV_SYMBOL_PAUSE);
        
        lv_obj_add_event_cb(btn_play,music_play_event_cb,LV_EVENT_CLICKED,NULL);


        music_btn_last=lv_btn_create(music_bg_obj);                      /*创建上一首按钮*/
        lv_obj_set_style_bg_opa(music_btn_last,255,LV_PART_MAIN);
        lv_obj_set_size(music_btn_last,30,30);
        lv_obj_align(music_btn_last,LV_ALIGN_BOTTOM_MID,-60,-20);
        lv_obj_t*btn_last_lb=lv_label_create(music_btn_last);
        lv_obj_center(btn_last_lb);
        lv_label_set_text(btn_last_lb,LV_SYMBOL_PREV);
        lv_obj_add_event_cb(music_btn_last,music_prv_next_cb,LV_EVENT_CLICKED,NULL);      /*添加事件回调函数,点击触发*/

        music_btn_next=lv_btn_create(music_bg_obj);              /*创建下一首按钮*/
        lv_obj_set_style_bg_opa(music_btn_next,255,LV_PART_MAIN);
        lv_obj_set_size(music_btn_next,30,30);
        lv_obj_align(music_btn_next,LV_ALIGN_BOTTOM_MID,60,-20);
        lv_obj_t*btn_next_lb=lv_label_create(music_btn_next);
        lv_obj_center(btn_next_lb);
        lv_label_set_text(btn_next_lb,LV_SYMBOL_NEXT);
        lv_obj_add_event_cb(music_btn_next,music_prv_next_cb,LV_EVENT_CLICKED,NULL);      /*添加事件回调函数,点击触发*/

        btn_cycle_sigle=lv_btn_create(music_bg_obj);        /*创建全局循环，单曲循环按钮*/
        lv_obj_set_style_bg_opa(btn_cycle_sigle,255,LV_PART_MAIN);
        lv_obj_set_size(btn_cycle_sigle,60,30);
        lv_obj_align(btn_cycle_sigle,LV_ALIGN_BOTTOM_MID,140,-20);
        btn_cycle_sigle_lb=lv_label_create(btn_cycle_sigle);  /*创建全局循环，单曲循环按钮标签*/
        lv_obj_set_style_text_font(btn_cycle_sigle_lb,&myFont12,0); /*设置中文字体*/
        lv_label_set_text(btn_cycle_sigle_lb,"单曲");/*单曲循环*/
        lv_obj_center(btn_cycle_sigle_lb);
        lv_obj_add_event_cb(btn_cycle_sigle,music_play_circular,LV_EVENT_CLICKED,NULL); /*为文件列表菜单按钮添加回调函数，点击触发*/

        f_menu_btn=lv_btn_create(music_bg_obj);                        /*创建文件列表菜单*/
        lv_obj_add_event_cb(f_menu_btn,music_filelist_btn_cb,LV_EVENT_CLICKED,NULL);/*为文件列表菜单按钮添加回调函数，点击触发*/
        lv_obj_set_style_bg_opa(f_menu_btn,255,LV_PART_MAIN);
        lv_obj_set_size(f_menu_btn,30,30);
        lv_obj_align(f_menu_btn,LV_ALIGN_TOP_RIGHT,-40,40);
        lv_obj_t*f_enum_btn_lb=lv_label_create(f_menu_btn);
        lv_obj_center(f_enum_btn_lb);
        lv_label_set_text(f_enum_btn_lb,LV_SYMBOL_LIST );
        
        wav_get_fmt_info("1:/MUSIC/这条街.wav");
        music_config_I2S_DMA();
        es8388_spkvol_set(10);                                                /*设置喇叭音量为10即33%*/
        lv_slider_set_value(music_slider2,10,LV_ANIM_OFF);                    /*设置音量滑块当前值*/   
        music_opera_struct.pause_play=0;/*标记暂停播放*/
        enter__music_player=1;/*标记已进入音乐播放器*/
        vTaskResume(task_music_handle); /*恢复音乐播放器任务*/
        

}

void music_event_cb(lv_event_t*e)
{     
        lv_obj_t*target;
        lv_event_code_t event_code;
    
        target=lv_event_get_target(e);
        event_code=lv_event_get_code(e);

        if(target==music_obj) 
        {
            if(event_code==LV_EVENT_PRESSED)
             {
                vTaskResume(task_beep_handle); /*解挂蜂鸣器任务，产生蜂鸣器音效*/
                lv_obj_set_style_bg_img_src(music_obj,"F:/myicon/红色.bmp",0);    /*设置按钮部件背景图片源*/
             } 
             else
             {
                lv_obj_add_flag(desk_obj,LV_OBJ_FLAG_HIDDEN);/*隐藏桌面背景*/
                lv_obj_del_async(desk_obj);                  /*异步删除桌面背景*/

                music_generate(); 
      
             }
        }
         if(target==music_exit_btn)
        {

                    enter__music_player=0;/*标记未进入音乐播放器模式*/
                    wav_close();/*关闭音乐文件、清空内存、失能DMA、IIS，关闭声音*/
                    myfree(SRAMIN,music_file_operate);  /*释放音频文件操作结构体内存*/
                    
                    lv_obj_add_flag(music_bg_obj,LV_OBJ_FLAG_HIDDEN);       /*隐藏音乐播放器*/
                    lv_obj_add_flag(music_exit_btn,LV_OBJ_FLAG_HIDDEN);     /*隐藏音乐播放器退出按钮*/
                    lv_obj_del_async(music_bg_obj);                         /*异步删除音乐播放器*/
                    desk_generate();        /*显示桌面*/
            
        }
    

}
/*********************************************************音乐播放器code_end*************************************************************************/


/*********************************************************图片浏览code_start************************************************************************/
/*
 *图片浏览
 *实现上一页、下一页图片文件切换，文件列表浏览、退回桌面按钮
 */
lv_obj_t *pictrue_flist_bg_obj;    /*图片文件列表背景*/
lv_obj_t *picture_btn_player;      /*播放、暂停按钮*/
lv_obj_t *picture_btn_player_lb;   /*播放、暂停按钮标签*/
lv_obj_t *picture_btn_prv;         /*播放上一个文件*/
lv_obj_t *picture_btn_next;        /*播放下一个文件*/
static lv_timer_t* mypicture_timer;            /*定时器对象，用于循环播放图片*/
static uint8_t create_file_management=0;/*通过图片列表按钮进入文件管理app的次数*/

void picture_lv_timer_cb(lv_timer_t*timer);    /*图片播放定时器回调函数*/
void picture_btn_exit_cb(lv_event_t*e);        /*退出图片界面按钮回调函数*/
void picture_prv_next_pause_cb(lv_event_t*e);  /*切换图片、循环播放按钮回调函数*/
void picture_filelist_cb(lv_event_t*e);        /*图片文件列表按钮回调函数*/
void picture_file_child_event_cb(lv_event_t*e);/*图片文件列表子项事件回调函数*/



/*
 *图片浏览器
 *定时器回调函数，用于循环播放图片
 */
void picture_lv_timer_cb(lv_timer_t*timer)
{
    
    if(picture_current_fdirname->current_picture_type==1)   /*当前显示gif图片*/
    {
        lv_gif_t* gif=(lv_gif_t*)gif_picture;
        lv_timer_pause(gif->timer);         /*暂停gif定时器*/ 
        lv_obj_add_flag(gif_picture,LV_OBJ_FLAG_HIDDEN);       /*隐藏gif*/
        lv_obj_del(gif_picture);                               /*删除gif对象*/ /*使用异步删除，如果下一个图片跟这个图片所需内存之和大于动态内存，将会导致图片播放失败，程序异常*/
        gif_picture=NULL;
    }
    else if(picture_current_fdirname->current_picture_type==2) /*当前显示bmp,png,jpg图片*/
    {
        lv_obj_add_flag(pictrue_player_obj,LV_OBJ_FLAG_HIDDEN);/*隐藏bmp,png,jpg*/
        lv_obj_del(pictrue_player_obj);                        /*删除bmp,png,jpg对象*/ 
        pictrue_player_obj=NULL;
    }  
    
    picture_current_fdirname->current_picture_type=0;          /*未显示图片*/
        
    picture_current_fdirname->file_path_for_open[0]='\0';      /*初始化将要打开的文件绝对路径*/
    strcat(picture_current_fdirname->file_path_for_open,picture_current_fdirname->current_dir_path); /*将当前打开目录拼接到将要打开的目录*/
    strcat(picture_current_fdirname->file_path_for_open,"/"); /*将当前打开目录拼接到将要打开的目录*/
    if(picture_current_fdirname->file_path_for_open[0]=='0')
    {
        picture_current_fdirname->file_path_for_open[0]='F'; /*磁盘名修改为适配LVGL*/
    }
    else if(picture_current_fdirname->file_path_for_open[0]=='1')
    {
        picture_current_fdirname->file_path_for_open[0]='T'; /*磁盘名修改为适配LVGL*/
    }
    
    fileextension_t file_type;  /*图片文件类型*/
        
    if(picture_current_fdirname->current_play_file_num==(picture_current_fdirname->file_num-1))  /*如果当前播放的是末尾序号的图片*/
    {
        picture_current_fdirname->current_play_file_num=0;            /*将当前播放图片设置为0序号图片*/
    }
    else
    {
        picture_current_fdirname->current_play_file_num++;            /*将当前播放图片设置为下一个序号图片*/
    }  
                
    file_type= file_extension(picture_current_fdirname->current_filename_buf[picture_current_fdirname->current_play_file_num]); /*识别将要显示的图片文件类型*/            
    strcat(picture_current_fdirname->file_path_for_open,picture_current_fdirname->current_filename_buf[picture_current_fdirname->current_play_file_num]);   /*拼接成绝对路径*/            
                    
    if(file_type==gif) /*将要显示的图片为gif*/
    {
        gif_picture=lv_gif_create(picture_area);                      /*gif图片显示对象*/
        lv_obj_center(gif_picture);
        lv_gif_set_src(gif_picture,picture_current_fdirname->file_path_for_open);                     /*图片源指向*/
        lv_label_set_text(picture_curret_openfilename_lb,(char*)(picture_current_fdirname->current_filename_buf[picture_current_fdirname->current_play_file_num]));
                         /*设置标签当前打开文件名*/
                                    
        picture_current_fdirname->current_picture_type=1;             /*保存当前显示图片为gif*/
    }
    else
    {
        pictrue_player_obj=lv_img_create(picture_area);               /*bmp,png,jpg图片显示对象*/
        lv_obj_center(pictrue_player_obj);
        lv_img_set_src(pictrue_player_obj,picture_current_fdirname->file_path_for_open);            /*图片源指向*/
        lv_label_set_text(picture_curret_openfilename_lb,(char*)(picture_current_fdirname->current_filename_buf[picture_current_fdirname->current_play_file_num]));
                         /*设置标签当前打开文件名*/
                        
        picture_current_fdirname->current_picture_type=2;             /*保存当前显示图片为bmp,png,jpg*/
     }                 
    
}

 void picture_btn_exit_cb(lv_event_t*e)
 {
     if(mypicture_timer)   /*图片循环播放定时器指针不为NULL则删除*/
     {
            lv_timer_del(mypicture_timer);
            mypicture_timer=NULL;
     }
     
     myfree(SRAMIN,picture_current_fdirname);
     lv_obj_add_flag(picture_bg_obj,LV_OBJ_FLAG_HIDDEN);    /*隐藏图片浏览器*/
     lv_obj_del_async(picture_bg_obj);
     picture_bg_obj=NULL;
     create_file_management=0;  /*图片文件列表按钮进入文件管理app次数*/
         if(file_management_struct->app==3)/*如果图片浏览器占用了文件管理app*/
         {
   
            file_management_struct->app=0;
            file_management_struct->dir_layer=0;/*文件管理目录深度置0*/
            lv_obj_del(file_back_obj);/*删除文件管理界面*/
         }
     desk_generate();                                       /*显示桌面*/
 }

  void picture_prv_next_pause_cb(lv_event_t*e)              /*切换图片、循环播放按钮回调函数*/
 {
     
     if(picture_current_fdirname->filelist_and_play_open==0)/*文件列表、播放模式均未打开*/
    {

        lv_obj_t* target=lv_event_get_target(e);
        if(target==picture_btn_player)    /*触发事件的是播放、暂停按钮*/
        {
            mypicture_timer=lv_timer_create(picture_lv_timer_cb,6000,NULL);   /*创建图片播放定时器*/ /*每9000ms进入一次定时器*/
       //     gif_picture=lv_gif_create(picture_area);                        /*gif图片显示对象*/
            lv_label_set_text(picture_btn_player_lb,LV_SYMBOL_PLAY);
            picture_current_fdirname->filelist_and_play_open=2;               /*标记播放按钮已打开*/
        }
        else    /*触发事件的是“上一个”或“下一个”文件按钮*/
        {
            if(picture_current_fdirname->current_picture_type==1)             /*如果当前显示gif图片*/
            {
                lv_gif_t* gif=(lv_gif_t*)gif_picture;
                lv_timer_pause(gif->timer);                         /*暂停gif定时器*/ 
                lv_obj_add_flag(gif_picture,LV_OBJ_FLAG_HIDDEN);    /*隐藏gif*/
                lv_obj_del(gif_picture);                            /*删除gif对象*/ /*使用异步删除，如果下一个图片跟这个图片所需内存之和大于动态内存，将会导致图片播放失败，程序异常*/
                gif_picture=NULL;
            }
            else if(picture_current_fdirname->current_picture_type==2)   /*当前显示bmp,png,jpg图片*/
            {
                lv_obj_add_flag(pictrue_player_obj,LV_OBJ_FLAG_HIDDEN);  /*隐藏bmp,png,jpg*/
                lv_obj_del(pictrue_player_obj);                          /*异步删除bmp,png,jpg对象*/ 
                pictrue_player_obj=NULL;
            }                                                   
            picture_current_fdirname->current_picture_type=0;            /*标记未显示图片*/
            
            picture_current_fdirname->file_path_for_open[0]='\0';        /*初始化将要打开的文件绝对路径*/
            strcat(picture_current_fdirname->file_path_for_open,picture_current_fdirname->current_dir_path);
            strcat(picture_current_fdirname->file_path_for_open,"/"); /*将当前打开目录拼接到将要打开的目录*/
            
                if(picture_current_fdirname->file_path_for_open[0]=='0')
                {
                    picture_current_fdirname->file_path_for_open[0]='F'; /*磁盘名修改为适配LVGL*/
                }
                else if(picture_current_fdirname->file_path_for_open[0]=='1')
                {
                    picture_current_fdirname->file_path_for_open[0]='T'; /*磁盘名修改为适配LVGL*/
                }
            
            fileextension_t file_type;     /*图片文件类型*/            
            
            if(target==picture_btn_prv)    /*触发事件的是“上一个”文件按钮*/
            {
                if(picture_current_fdirname->current_play_file_num==0)  /*如果当前播放的是序号0的图片*/
                {
                    picture_current_fdirname->current_play_file_num=(picture_current_fdirname->file_num-1); /*将当前播放图片设置为末尾序号图片*/
                }
                else
                {
                    picture_current_fdirname->current_play_file_num--;  /*将当前播放图片设置为上一个序号图片*/
                }

            }
            else if(target==picture_btn_next) /*触发事件的是“下一个”文件按钮*/
            {
                if(picture_current_fdirname->current_play_file_num>=(picture_current_fdirname->file_num-1))  /*如果当前播放的是末尾序号的图片*/
                {
                    picture_current_fdirname->current_play_file_num=0; /*将当前播放图片设置为0序号图片*/
                }
                else
                {
                    picture_current_fdirname->current_play_file_num++; /*将当前播放图片设置为下一个序号图片*/
                }
            }

            file_type= file_extension(picture_current_fdirname->current_filename_buf[picture_current_fdirname->current_play_file_num]); /*识别将要显示的图片文件类型*/            
            strcat(picture_current_fdirname->file_path_for_open,picture_current_fdirname->current_filename_buf[picture_current_fdirname->current_play_file_num]);   /*拼接成绝对路径*/            
                    
            if(file_type==gif) /*将要显示的图片为gif*/
            {
                 gif_picture=lv_gif_create(picture_area);              /*gif图片显示对象*/
                 lv_obj_center(gif_picture);
                 lv_gif_set_src(gif_picture,picture_current_fdirname->file_path_for_open);        /*图片源指向*/
                 lv_label_set_text(picture_curret_openfilename_lb,(char*)picture_current_fdirname->file_path_for_open);
                         /*设置标签当前打开文件名*/
                                    
                 picture_current_fdirname->current_picture_type=1;                                /*标记当前显示图片为gif*/
            }
            else
            {
                 pictrue_player_obj=lv_img_create(picture_area);       /*bmp,png,jpg图片显示对象*/
                 lv_obj_center(pictrue_player_obj);
                 lv_img_set_src(pictrue_player_obj,picture_current_fdirname->file_path_for_open);  /*图片源指向*/
                 lv_label_set_text(picture_curret_openfilename_lb,(char*)picture_current_fdirname->file_path_for_open);
                         /*设置标签当前打开文件名*/
                        
                 picture_current_fdirname->current_picture_type=2;               /*标记当前显示图片为bmp,png,jpg*/
            }                
          
        }
    }
    else if(picture_current_fdirname->filelist_and_play_open==2)     /*播放按钮已打开*/
    {    
        if(mypicture_timer)   /*定时器指针不为NULL则删除*/
        {
            lv_timer_del(mypicture_timer);
            mypicture_timer=NULL;
            lv_label_set_text(picture_btn_player_lb,LV_SYMBOL_PAUSE);
            picture_current_fdirname->filelist_and_play_open=0;      /*文件列表、播放模式均未打开*/
        }
    }
 }

  void picture_filelist_cb(lv_event_t*e)                             /*图片文件列表按钮回调函数*/
 {
    
    if(picture_current_fdirname->filelist_and_play_open==0)   /*当前其他功能按键未占用*/
    {
        if(picture_current_fdirname->current_picture_type==1)        /*当前显示gif图片*/
        {
            lv_obj_add_flag(gif_picture,LV_OBJ_FLAG_HIDDEN);         /*隐藏gif*/
            lv_obj_del(gif_picture);                           /*异步删除gif对象*/
            gif_picture=NULL;
        }
        else if(picture_current_fdirname->current_picture_type==2)   /*当前显示bmp,png,jpg图片*/
        {
            lv_obj_add_flag(pictrue_player_obj,LV_OBJ_FLAG_HIDDEN);  /*隐藏bmp,png,jpg*/
            lv_obj_del(pictrue_player_obj);                    /*异步删除bmp,png,jpg对象*/ 
            pictrue_player_obj=NULL;
        }
        
        picture_current_fdirname->current_picture_type=0;            /*标记当前未显示图片*/
        lv_label_set_text(picture_curret_openfilename_lb," 请打开图片文件 ");
        picture_current_fdirname->current_play_file_num=0;          /*当前播放图片序号为0*/
        
        lv_obj_add_flag(picture_bg_obj,LV_OBJ_FLAG_HIDDEN);/*隐藏图片播放器*/
        if(create_file_management==0)
        {
            file_list_generate();/*打开文件管理器*/           
            file_management_struct->dir_layer=1;/*目录深度设为1*/
            file_management_struct->app=3;/*标记图片浏览器占用文件管理app*/
            create_file_management=1;
        }
        else
        {
            lv_obj_clear_flag(file_back_obj,LV_OBJ_FLAG_HIDDEN);   /*显示文件管理应用*/
        }
    }

 }

 void picture_generate(void)
 {
     uint8_t i=0;
     picture_current_fdirname=(current_dirandfilename_t *)mymalloc(SRAMIN,sizeof(current_dirandfilename_t)); /*内存申请*/
     picture_current_fdirname->current_picture_type=0;      /*初始化：无图片显示*/
     picture_current_fdirname->file_num=0;                  /*初始化：图片数量为0*/
     picture_current_fdirname->current_play_file_num=0;     /*初始化当前打开的图片为第0个*/
     picture_current_fdirname->file_path_for_open[0]='\0';  /*初始化待打开文件的绝对路径缓存*/
     picture_current_fdirname->current_dir_path[0]='\0' ;   /*初始化缓存*/
     picture_current_fdirname->filelist_and_play_open=0;
     mypicture_timer=NULL;                                  /*图片循环播放定时器指针变量置空*/
     for(i=0;i<40;i++)
     {
        picture_current_fdirname->current_filename_buf[i][0]='\0'; /*初始化缓存*/
     }
     
     picture_bg_obj=lv_obj_create(lv_scr_act());   /*创建背景对象*/
     
     lv_obj_set_size(picture_bg_obj,800,480);      /*设置背景大小*/

     picture_area=lv_obj_create(picture_bg_obj);   /*创建png,bmp,jpg图片浏览器显示区域容器*/
     lv_obj_set_size(picture_area,740,370);
     lv_obj_align(picture_area,LV_ALIGN_TOP_MID,0,15);
     

     lv_obj_t*picture_lb=lv_label_create(picture_bg_obj);
     lv_obj_set_style_text_font(picture_lb,&myFont12,0); /*设置中文字体*/
     lv_label_set_text(picture_lb,"文件路径:");
     lv_obj_set_size(picture_lb,80,30);
     lv_obj_align(picture_lb,LV_ALIGN_TOP_LEFT,30,0);
     
     
     picture_curret_openfilename_lb=lv_label_create(picture_bg_obj);
     lv_obj_set_style_text_font(picture_curret_openfilename_lb,&myFont12,0); /*设置中文字体*/
     lv_label_set_text(picture_curret_openfilename_lb,"请打开图片文件 ");   /*显示文件路径名*/
     lv_obj_set_size(picture_curret_openfilename_lb,640,30);
     lv_obj_align(picture_curret_openfilename_lb,LV_ALIGN_TOP_LEFT,110,0);

    lv_obj_t* picture_btn_exit=lv_btn_create(picture_bg_obj);                /*创建退出按钮*/
    lv_obj_set_size(picture_btn_exit,60,30);
    lv_obj_align(picture_btn_exit,LV_ALIGN_BOTTOM_RIGHT,-20,-10);
    lv_obj_t*picture_btn_exit_lb=lv_label_create(picture_btn_exit) ;                                            /*创建退出按钮标签*/
    lv_obj_set_style_text_font(picture_btn_exit_lb,&myFont12,0); /*设置中文字体*/
    lv_label_set_text(picture_btn_exit_lb," 退出 ");
    lv_obj_center(picture_btn_exit_lb);
    lv_obj_add_event_cb(picture_btn_exit,picture_btn_exit_cb,LV_EVENT_CLICKED,NULL);                            /*点击按钮触发事件*/

    lv_obj_t*picture_btn_file_list=lv_btn_create(picture_bg_obj);            /*创建图片浏览器文件列表菜单按钮*/
    lv_obj_set_size(picture_btn_file_list,60,30);
    lv_obj_align(picture_btn_file_list,LV_ALIGN_BOTTOM_MID,-240,-10);
    lv_obj_t*picture_btn_file_list_lb=lv_label_create(picture_btn_file_list) ;                                  /*创建图片浏览器文件列表按钮标签*/
    lv_label_set_text(picture_btn_file_list_lb,LV_SYMBOL_LIST);
    lv_obj_center(picture_btn_file_list_lb);
    lv_obj_add_event_cb(picture_btn_file_list,picture_filelist_cb,LV_EVENT_CLICKED,NULL);                       /*点击按钮触发事件*/
    
    picture_btn_player=lv_btn_create(picture_bg_obj);                       /*创建图片浏览器播放、暂停按钮*/
    lv_obj_set_size(picture_btn_player,60,30);
    lv_obj_align(picture_btn_player,LV_ALIGN_BOTTOM_MID,0,-10);
    picture_btn_player_lb=lv_label_create(picture_btn_player) ;                                                 /*创建图片浏览器播放按钮标签*/
    lv_label_set_text(picture_btn_player_lb,LV_SYMBOL_PAUSE);
    lv_obj_center(picture_btn_player_lb);
    lv_obj_add_event_cb(picture_btn_player,picture_prv_next_pause_cb,LV_EVENT_CLICKED,NULL);                    /*点击按钮触发事件*/

    picture_btn_prv=lv_btn_create(picture_bg_obj) ;                         /*创建上一个图片文件浏览按钮*/
    lv_obj_set_size(picture_btn_prv,60,30);
    lv_obj_align(picture_btn_prv,LV_ALIGN_BOTTOM_MID,-120,-10);
    lv_obj_t*picture_btn_prv_lb=lv_label_create(picture_btn_prv) ;                                              /*创建上一个图片文件浏览标签*/
    lv_label_set_text(picture_btn_prv_lb,LV_SYMBOL_PREV);
    lv_obj_center(picture_btn_prv_lb);
    lv_obj_add_event_cb(picture_btn_prv,picture_prv_next_pause_cb,LV_EVENT_CLICKED,NULL);                       /*点击按钮触发事件*/

    picture_btn_next=lv_btn_create(picture_bg_obj);                          /*创建下一个图片文件浏览按钮*/
    lv_obj_set_size(picture_btn_next,60,30);
    lv_obj_align(picture_btn_next,LV_ALIGN_BOTTOM_MID,120,-10);
    lv_obj_t*picture_btn_next_lb=lv_label_create(picture_btn_next) ;                                            /*创建下一个图片文件浏览标签*/
    lv_label_set_text(picture_btn_next_lb,LV_SYMBOL_NEXT);
    lv_obj_center(picture_btn_next_lb);
    lv_obj_add_event_cb(picture_btn_next,picture_prv_next_pause_cb,LV_EVENT_CLICKED,NULL);                      /*点击按钮触发事件*/

 }

 void picture_event_cb(lv_event_t*e)
 {
     lv_event_code_t event_type=lv_event_get_code(e);
     if(event_type==LV_EVENT_PRESSED)
     {
        vTaskResume(task_beep_handle);                                      /*解挂蜂鸣器任务，产生蜂鸣器音效*/
        lv_obj_set_style_bg_img_src(picture_obj,"F:/myicon/红色.bmp",0);    /*设置按钮部件背景图片源*/
     }
     else
     {
         lv_obj_add_flag(desk_obj,LV_OBJ_FLAG_HIDDEN);    /*隐藏桌面*/
         lv_obj_del_async(desk_obj);                      /*只是单单隐藏而是没有删除，导致进入图片浏览器后无法退回桌面，理论上只是隐藏也可退回桌面*/
         desk_obj=NULL;
         picture_generate();                              /*显示图片浏览器桌面*/ 
         get_filename_to_buf("1:/示例图片",picture_current_fdirname,2);        /*启动时默认读取该目录下文件名到缓存；1：代表TF卡*/
     }

 }


/*********************************************************图片浏览code_end******************************** ****************************************/

 
 





 
 
 
 
