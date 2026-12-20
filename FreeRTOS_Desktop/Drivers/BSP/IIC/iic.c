/*
 * 本IIC驱动适配EEPROM、ES8388音频解码、GT911LCD触控芯片
 * IIC起始位、结束位、应答位单独编写成函数
 */


#include "./BSP/IIC/iic.h"


/*
 *@brief    iic引脚初始化函数  
 *@param    device设备号
 *retval    无
 */
void my_iic_init(uint8_t device)
{
  GPIO_InitTypeDef iic_io_struct;
	
    if(device==EEPROM_ES8388)/*EEPROM_ES8388的iic通信引脚初始化*/
    {
            __HAL_RCC_IICSDA_CLK_ENABLE();                 /*使能IIC_SDA引脚*/
            __HAL_RCC_IICSCL_CLK_ENABLE();                 /*使能IIC_SCL引脚*/
             
            iic_io_struct.Pin=SDA_PIN ;                    /*PIN_8为SCL,PIN_9为SDA*/
            iic_io_struct.Mode=GPIO_MODE_OUTPUT_OD;
            iic_io_struct.Pull=GPIO_PULLUP;
            iic_io_struct.Speed=GPIO_SPEED_FREQ_HIGH;
            HAL_GPIO_Init(SDA_GPIO  ,&iic_io_struct);
            
            iic_io_struct.Pin=  SCL_PIN;                    /*PIN_8为SCL,PIN_9为SDA*/
            iic_io_struct.Mode=GPIO_MODE_OUTPUT_PP;
            HAL_GPIO_Init(SCL_GPIO ,&iic_io_struct);
	}
    else if(device==GT911)/*GT911的iic通信引脚初始化*/
    {
            __HAL_RCC_GT911SDA_CLK_ENABLE();               /*使能GT911IIC_SDA引脚*/
            __HAL_RCC_GT911SCL_CLK_ENABLE();               /*使能GT911IIC_SCL引脚*/
             
            iic_io_struct.Pin= GT911SDA_PIN;               /*PIN_0为SCL,PIN_11为SDA*/
            iic_io_struct.Mode=GPIO_MODE_OUTPUT_OD;
            iic_io_struct.Pull=GPIO_PULLUP;
            iic_io_struct.Speed=GPIO_SPEED_FREQ_HIGH;
            HAL_GPIO_Init(GT911SDA_GPIO ,&iic_io_struct);   /*初始化SDA*/
            
            iic_io_struct.Pin= GT911SCL_PIN;               /*PIN_0为SCL,PIN_11为SDA*/   
            iic_io_struct.Mode=GPIO_MODE_OUTPUT_PP;
            HAL_GPIO_Init( GT911SCL_GPIO,&iic_io_struct);    /*初始化SCL*/
    
    }
}

/*
 *@brief    产生iic起始信号  
 *@param    device设备号
 *retval    无
 */
void xl_iic_start(uint8_t device)
{
    
        if(device==EEPROM_ES8388)
        {
              SCL_LOW();
                 delay_us(2);
              SDA_HIGH();
                 delay_us(2);
              SCL_HIGH();     /*此处错误写成了GT911SDA_HIGH();导致es8388初始化失败，音乐播放失败*/
                 delay_us(2);
        
              SDA_LOW();
                 delay_us(1);
              SCL_LOW();
                 delay_us(2);	
        
        }
        else if(device==GT911)
        {
              GT911SCL_LOW();
                 delay_us(2);
              GT911SDA_HIGH();
                 delay_us(2);
              GT911SCL_HIGH();
                 delay_us(2);
        
              GT911SDA_LOW();
                 delay_us(1);
              GT911SCL_LOW();
                 delay_us(2); 
        }
	
}

/*
 *@brief    产生iic停止信号  
 *@param    device设备号
 *retval    无
 */
void xl_iic_stop(uint8_t device)
{
    
    if(device==EEPROM_ES8388)/*EEPROM_ES8388的iic通信*/
    {
      SCL_LOW();	
                delay_us(1);
      SDA_LOW();
                delay_us(2);
      SCL_HIGH();
                delay_us(1);
      SDA_HIGH();
                delay_us(2);
      
	}
    else if(device==GT911)/*GT911的iic通信*/
    {
      GT911SCL_LOW();	
                    delay_us(1);
      GT911SDA_LOW();
                    delay_us(2);
      GT911SCL_HIGH();
                    delay_us(1);
      GT911SDA_HIGH();
                    delay_us(2);
    }    
}

/*
 *@brief    主机产生iic应答信号  
 *@param    device设备号
 *retval    无
 */
void xl_iic_ack(uint8_t device)
{
    if(device==EEPROM_ES8388)/*EEPROM_ES8388的iic通信*/
    {
      SCL_LOW();	
                delay_us(1);
      SDA_LOW();
                delay_us(2);
      SCL_HIGH();
                delay_us(2);
	}
    else if(device==GT911)/*GT911的iic通信*/
    {
      GT911SCL_LOW();	
                    delay_us(1);
      GT911SDA_LOW();
                    delay_us(2);
      GT911SCL_HIGH();
                    delay_us(2);
    }    
}

/*
 *@brief    主机产生iic非应答信号  
 *@param    device设备号
 *retval    无
 */
void xl_iic_nack(uint8_t device)
{
    if(device==EEPROM_ES8388)/*EEPROM_ES8388的iic通信*/
    {
      SCL_LOW();	
                delay_us(1);
      SDA_HIGH();
                delay_us(2);
      SCL_HIGH();
                delay_us(2);
	}
    else if(device==GT911)/*GT911的iic通信*/
    {
      GT911SCL_LOW();	
                    delay_us(1);
      GT911SDA_HIGH();
                    delay_us(2);
      GT911SCL_HIGH();
                    delay_us(2);
    
    }    

}

/*实际上等待从机ack后SDA线是低电平，
  此时接start，SCL拉高SDA拉低，
  代表着一个结束信号，
  因为SCL拉高后SDA还是低电平，
  此时再把SDA拉高则会触发停止信号*/

/*
 *@brief    主机检测iic从机应答信号
 *@param    device设备号
 *retval    0则检测到从机应答，1检到从机非应答信号
 */
uint8_t xl_iic_wait_ack(uint8_t device)
{
  uint8_t wait=0;

    if(device==EEPROM_ES8388)/*EEPROM_ES8388的iic通信*/
    {
        SCL_LOW();	
                    delay_us(1);
        SDA_HIGH();
                    delay_us(2);
        SCL_HIGH();
                    delay_us(2); 
        
        while(SDA_ReadPin() && (wait != 10))
        {
            wait++;
            delay_us(1);
        
        }
        if(wait==10)
        {
          return 1;/*返回1表示应答超时*/
        }
        else
        {
           #if  IIC_DEBUG 
                printf("应答时间为：%dus\r\n",wait);
           #endif 
            return 0;/*返回0表示有应答*/
        }
	}
    else if(device==GT911)/*GT911的iic通信*/
    {
        GT911SCL_LOW();	
                delay_us(1);
        GT911SDA_HIGH();
                delay_us(2);
        GT911SCL_HIGH();
                delay_us(2); 
        
        while(GT911SDA_ReadPin() && (wait != 10))
        {
            wait++;
            delay_us(1);
        
        }
        if(wait==10)
        {
          return 1;/*返回1表示应答超时*/
        }
        else
        {
           #if  IIC_DEBUG 
                printf("应答时间为：%dus\r\n",wait);
           #endif 
            return 0;/*返回0表示有应答*/
        }
    
    }	
    return 0;/*返回0表示有应答*/
}

/*
 *@brief    主机向从机写1字节数据 
 *@param    device设备号
 *retval    无
 */
void xl_iic_write_byte(uint8_t device,uint8_t dat)
{
	uint8_t i=0;
    uint8_t date;
	date=dat;
	
     if(device==EEPROM_ES8388)/*EEPROM_ES8388的iic通信*/
    { 
      	for(i=0;i<8;i++)
	    {

            SCL_LOW();	
            delay_us(1);
            
            if(date & 0x80)
            {
              SDA_HIGH();
                
              #if  IIC_DEBUG 
                    printf("写入1\r\n");
              #endif  
                
              delay_us(2);
            }
            else
            {
              SDA_LOW();
                
              #if  IIC_DEBUG
                    printf("写入0\r\n");
              #endif
                
              delay_us(2);
            }
            
           SCL_HIGH();
           delay_us(20);
            
           date=date<<1;
	
	    }
    
    }
    else if(device==GT911)/*GT911的iic通信*/
    {
        for(i=0;i<8;i++)
	    {

            GT911SCL_LOW();	
            delay_us(1);
            
            if(date & 0x80)
            {
              GT911SDA_HIGH();
                
              #if  IIC_DEBUG 
                    printf("写入1\r\n");
              #endif  
                
              delay_us(2);
            }
            else
            {
              GT911SDA_LOW();
                
              #if  IIC_DEBUG
                    printf("写入0\r\n");
              #endif
                
              delay_us(2);
            }
            
           GT911SCL_HIGH();
           delay_us(20);
            
           date=date<<1;
	
	    }
    }

}

/*
 *@brief    主机向从机读1字节数据  
 *@param    device设备号
 *retval    返回数据
 */
uint8_t xl_iic_read_byte(uint8_t device)
{
  uint8_t i=0;
  uint8_t date=0;
	if(device==EEPROM_ES8388)/*EEPROM_ES8388的iic通信*/
    { 
        	SDA_HIGH();
	
            for(i=0;i<8;i++)
            {
              SCL_LOW();	
              delay_us(2);
                
              SCL_HIGH();
              delay_us(2);
                
              date=date<<1;
              if(SDA_ReadPin())
                {
                  date |=0x01;
                    
                  #if IIC_DEBUG  
                        printf("读取1\r\n");
                  #endif
                }
              else
                {
                  date &=0xFE;
                    
                  #if IIC_DEBUG  
                        printf("读取0\r\n");
                  #endif 
                    
                }
            }
    }
    else if(device==GT911)/*GT911的iic通信*/
    {
        	GT911SDA_HIGH();
	
            for(i=0;i<8;i++)
            {
              GT911SCL_LOW();	
              delay_us(2);
                
              GT911SCL_HIGH();
              delay_us(2);
                
              date=date<<1;
              if(GT911SDA_ReadPin())
                {
                  date |=0x01;
                    
                  #if IIC_DEBUG  
                        printf("读取1\r\n");
                  #endif
                }
              else
                {
                  date &=0xFE;
                    
                  #if IIC_DEBUG  
                        printf("读取0\r\n");
                  #endif 
                    
                }
            }        
    }

	return date;

}


/*************************************以下为对外接口函数*********************************************************/

/*
 *@brief    向从机指定内存地址发送一个字节数据 
 *@param    device设备号
 *@param    device_addr从机硬件地址
 *@param    device_mem_addr从机内存地址（或命令）
 *@param    data待发送的数据（或命令参数）
 *retval    无
 */
void xl_iic_send_byte(uint8_t device,uint8_t device_addr,uint8_t device_mem_addr,uint8_t data)
{
    
    xl_iic_start(device);                                   /*产生起始信号*/
    xl_iic_write_byte(device,((device_addr <<1)|0));        /*锁定指定从机(写入)*/
    xl_iic_wait_ack(device);                                /*等待从机应答*/
    xl_iic_write_byte(device,device_mem_addr);              /*写入从机内存地址*/
    xl_iic_wait_ack(device);                                /*等待从机应答*/
    xl_iic_write_byte(device,data);                         /*向从机写入数据*/
    xl_iic_wait_ack(device);                                /*等待从机应答*/
    xl_iic_stop(device);                                    /*产生停止信号，结束通信*/
}

/*
 *@brief    向从机指定内存地址接收一个字节数据
 *@param    device设备号
 *@param    device_addr从机硬件地址
 *@param    device_mem_addr从机内存地址
 *retval    返回读取到的数据
 */
uint8_t xl_iic_recieve_byte(uint8_t device,uint8_t device_addr,uint8_t device_mem_addr)
{

    uint8_t  data;
    
        xl_iic_start(device);                                  /*产生起始信号*/
        xl_iic_write_byte(device,((device_addr <<1)|0));       /*锁定指定从机（写入）*/
        xl_iic_wait_ack(device);                               /*等待从机应答*/
        xl_iic_write_byte(device,device_mem_addr);             /*写入从机内存地址*/
        xl_iic_wait_ack(device);                               /*等待从机应答*/
        xl_iic_start(device);                                  /*产生起始信号*/
        xl_iic_write_byte(device,((device_addr <<1)|1));       /*锁定指定从机（读取）*/
        xl_iic_wait_ack(device);                               /*等待从机应答*/
        data=xl_iic_read_byte(device);                         /*读取一个字节*/
        xl_iic_nack(device);                                   /*发送非应答信号*/
        xl_iic_stop(device);                                   /*产生停止信号，结束通信*/

    return data;                /*返回数据*/
}




