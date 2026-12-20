/*
 *@brief 磁场监测（指南针）
 */

#include "./BSP/ST480MC/st480mc.h"

 /*EEPROM_ES8388_ST480MC公用设备号/这三个设备共用时钟、数据引脚*/

void my_st480mc_init(void)
{
	uint8_t state;
	uint8_t i=0;
	
  my_iic_init(EEPROM_ES8388);         /*iic接口初始化*/
	for(i=0;i<20;i++)
	{/*给st480mc发送复位命令*/
		
		xl_iic_start(EEPROM_ES8388);
		xl_iic_write_byte(EEPROM_ES8388,0x18);
		xl_iic_wait_ack(EEPROM_ES8388);
		xl_iic_write_byte(EEPROM_ES8388,0xF0);
		xl_iic_wait_ack(EEPROM_ES8388);
		
		xl_iic_start(EEPROM_ES8388);
	    xl_iic_write_byte(EEPROM_ES8388,0x19);
		xl_iic_wait_ack(EEPROM_ES8388);
		delay_ms(20);/*不加延时初始化将会失败*/
		state=xl_iic_read_byte(EEPROM_ES8388);
		xl_iic_nack(EEPROM_ES8388);
		xl_iic_stop(EEPROM_ES8388);
		
//		if(state & 0x10)
//		{
//            printf("st480mc初始化失败\r\n");
//			
//		}
//		else
//		{
//            printf("st480mc初始化成功\r\n");
//			break;
//		}
	}

}


void st480mc_set_single_mode(void)
{
        xl_iic_start(EEPROM_ES8388);
		xl_iic_write_byte(EEPROM_ES8388,0x18);
		xl_iic_wait_ack(EEPROM_ES8388);
		xl_iic_write_byte(EEPROM_ES8388,0x3E);
		xl_iic_wait_ack(EEPROM_ES8388);
//		iic_start();
//	  iic_write_byte(0x19);
//		iic_wait_ack();
//		delay_ms(20);/*不加延时初始化将会失败*/
//	  iic_read_date();
//		iic_nack();
	
	/*发送了单次转换模式后可以不读取state*/
		xl_iic_stop(EEPROM_ES8388);
    delay_ms(20);
	  
}

void st480mc_read_xyz(uint8_t * recept_buf)
{
	uint8_t i=0;
	
		xl_iic_start(EEPROM_ES8388);
		xl_iic_write_byte(EEPROM_ES8388,0x18);
		xl_iic_wait_ack(EEPROM_ES8388);
		xl_iic_write_byte(EEPROM_ES8388,0x4E);
		xl_iic_wait_ack(EEPROM_ES8388);	
	
        xl_iic_start(EEPROM_ES8388);
        xl_iic_write_byte(EEPROM_ES8388,0x19);
		xl_iic_wait_ack(EEPROM_ES8388);
	
	for(i=0;i<7;i++)
	{	
	  *recept_buf=xl_iic_read_byte(EEPROM_ES8388);
		xl_iic_ack(EEPROM_ES8388);
		recept_buf++;
	}
	xl_iic_stop(EEPROM_ES8388); 
}


uint16_t st480mc_get_angle(uint8_t *buf)
{
	uint16_t angle;
	short int x ;
	short int y ;
	short int z ;
  x=(short int)buf[1]<<8 | buf[2];
	y=(short int)buf[3]<<8 | buf[4];
	z=(short int)buf[5]<<8 | buf[6];
	
	x=-x;
	
	if(y==0 && x>0)
	{
	  angle=0;
		
	}
	
		if(y==0 && x<0)
	{
	  angle=180;
		
	}
	
		if(x==0 && y>0)
	{
	  angle=90;
		
	}
	
		if(x==0 && y<0)
	{
	  angle=270;
		
	}
	
	if(x>0 && y>0)/*第一象限*/
	{
	  angle=(180*atan((double)y/x))/3.14159;
		
	}
	
	if(x<0 && y>0)/*第二象限*/
	{
	  angle=180+(180*atan((double)y/x))/3.14159;
		
	}	
	
	if(x<0 && y<0)/*第三象限*/
	{
	  angle=180+(180*atan((double)y/x))/3.14159;
		
	}	
	
	if(x>0 && y<0)/*第四象限*/
	{
	  angle=360+(180*atan((double)y/x))/3.14159;
		if(angle==360)
		{
		  angle=0;
			
		}
		
	}	
	
	return angle;
	
}











