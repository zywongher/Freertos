
/*
 *GT911为LCD1963触控芯片
 */

#include "./BSP/GT911/gt911.h"


void my_gt911_init(void)
{
	my_iic_init(GT911);
	xl_iic_stop(GT911);
	
    __HAL_RCC_GPIOB_CLK_ENABLE();/*使能PB0引脚（SCLK）PB1（INT）*/
	__HAL_RCC_GPIOC_CLK_ENABLE();/*使能PC13引脚RST*/

	
	GPIO_InitTypeDef  my_gpiob_init_struct;
	GPIO_InitTypeDef  my_gpioc_init_struct;
	
	my_gpiob_init_struct.Mode=GPIO_MODE_OUTPUT_PP;
	my_gpiob_init_struct.Pin=GPIO_PIN_1;
	my_gpiob_init_struct.Pull=GPIO_PULLUP;
	my_gpiob_init_struct.Speed=GPIO_SPEED_FREQ_HIGH;
	 
	HAL_GPIO_Init(GPIOB ,&my_gpiob_init_struct);
	
	
	my_gpioc_init_struct.Mode=GPIO_MODE_OUTPUT_PP;
	my_gpioc_init_struct.Pin=GPIO_PIN_13;/*RST引脚*/
	my_gpioc_init_struct.Pull=GPIO_PULLUP;
	my_gpioc_init_struct.Speed=GPIO_SPEED_FREQ_HIGH;
	 
	HAL_GPIO_Init(GPIOC ,&my_gpioc_init_struct);
	
	HAL_GPIO_WritePin(GPIOC ,GPIO_PIN_13 ,GPIO_PIN_RESET);/*拉低RST*/
	HAL_GPIO_WritePin(GPIOB ,GPIO_PIN_1 ,GPIO_PIN_RESET);/*拉低INT*/
    delay_ms(10);
	
	HAL_GPIO_WritePin(GPIOB ,GPIO_PIN_1 ,GPIO_PIN_SET);/*拉高INT*/
    delay_ms(10);
	
	HAL_GPIO_WritePin(GPIOC ,GPIO_PIN_13 ,GPIO_PIN_SET);/*拉高RST*/
	delay_ms(10);
	
	my_gpiob_init_struct.Mode=GPIO_MODE_INPUT;
	my_gpiob_init_struct.Pin=GPIO_PIN_1;
	my_gpiob_init_struct.Pull=GPIO_NOPULL;
	my_gpiob_init_struct.Speed=GPIO_SPEED_FREQ_HIGH;
	 
	HAL_GPIO_Init(GPIOB ,&my_gpiob_init_struct);/*将INT设为浮空输入*/
	/*此时GT911的通信地址变为0x28/0x29*/
	delay_ms(100);
	
	gt911_write_cmd(0x02);/*软复位*/
	delay_ms(10);
	gt911_write_cmd(0x00);/*结束软复位开始正常读模式*/
	delay_ms(10);
	
}

/*@brief    只支持单个坐标读取
 *@param    addr所要读取寄存器的地址16位
 *@param    x存放X坐标变量的指针
 *@param    y存放Y坐标变量的指针
 *@retval   无 
 */
void gt911_read_xy(uint16_t addr ,int16_t * x ,int16_t * y)
{
	uint8_t gt911_addr;
	uint16_t x_data=0;
	uint16_t y_data=0;
	(*x)=0;
	(*y)=0;
	
	
	if(gt911_read_sta())/*读状态寄存器*/
	{
	 //lcd_show_string(50, 320, 240, 32, 32, "sta_ready", RED);
	 xl_iic_start(GT911);
   xl_iic_write_byte(GT911,0x28);
	 xl_iic_wait_ack(GT911);
	 gt911_addr=(addr>>8);
	 xl_iic_write_byte(GT911,gt911_addr);/*发送高位寄存器地址*/
	 xl_iic_wait_ack(GT911);
	 gt911_addr=addr&0xFF;
	 xl_iic_write_byte(GT911,gt911_addr);/*发送低位寄存器地址*/
	 xl_iic_wait_ack(GT911);
   xl_iic_stop(GT911);
	 
	 xl_iic_start(GT911);
	 xl_iic_write_byte(GT911,0x29);
	 xl_iic_wait_ack(GT911);
	 (*x)=xl_iic_read_byte(GT911);
	 xl_iic_ack(GT911);
	 x_data=xl_iic_read_byte(GT911);
	 xl_iic_ack(GT911);
	 x_data=x_data<<8;
	 (*x)=(*x) + x_data;
	 
	 (*y)=xl_iic_read_byte(GT911);
	 xl_iic_ack(GT911);
	 y_data=xl_iic_read_byte(GT911);
	 xl_iic_nack(GT911);
	 y_data=y_data<<8;
	 (*y)=(*y) + y_data;
	 
	 xl_iic_stop(GT911);
    }
	else
	{
	  //lcd_show_string(50, 320, 240, 32, 32, "sta_noready", RED);
	}
	
	gt911_clear_sta();/*读完坐标值后需立刻将状态寄存器清零*/
 
}


void gt911_clear_sta(void)
{
   xl_iic_start(GT911);
   xl_iic_write_byte(GT911,0x28);
   xl_iic_wait_ack(GT911);
	 xl_iic_write_byte(GT911,0x81);/*发送高位寄存器地址*/
	 xl_iic_wait_ack(GT911);
	 xl_iic_write_byte(GT911,0x4E);/*发送低位寄存器地址*/
	 xl_iic_wait_ack(GT911);
	 xl_iic_write_byte(GT911,0x00);
	 xl_iic_wait_ack(GT911);
	 xl_iic_stop(GT911);
}

/*
 *@brief    读取触摸状态返回值为1则有按下，为0则没有按下
 *@param    无
 *@retval   返回触摸状态值
 */
uint8_t gt911_read_sta(void)
{
	 uint8_t sta=0;
	
   xl_iic_start(GT911);
   xl_iic_write_byte(GT911,0x28);
   xl_iic_wait_ack(GT911);
	 xl_iic_write_byte(GT911,0x81);/*发送高位寄存器地址*/
	 xl_iic_wait_ack(GT911);
	 xl_iic_write_byte(GT911,0x4E);/*发送低位寄存器地址*/
	 xl_iic_wait_ack(GT911);
	 xl_iic_stop(GT911);
	
	 xl_iic_start(GT911);
	 xl_iic_write_byte(GT911,0x29);
   xl_iic_wait_ack(GT911);
	 sta=xl_iic_read_byte(GT911);
	 xl_iic_nack(GT911);
	 xl_iic_stop(GT911);
	 
	 
	 if(sta & 0x80)
	 {
	   return 1;
	 }
	 else
	 {
	   return 0;
	 }
	
}


void gt911_write_cmd(uint8_t cmd)
{
   xl_iic_start(GT911);
   xl_iic_write_byte(GT911,0x28);
   xl_iic_wait_ack(GT911);
	 xl_iic_write_byte(GT911,0x80);/*发送高位寄存器地址*/
	 xl_iic_wait_ack(GT911);
	 xl_iic_write_byte(GT911,0x40);/*发送低位寄存器地址*/
	 xl_iic_wait_ack(GT911);
	 xl_iic_write_byte(GT911,cmd);
	 xl_iic_wait_ack(GT911);
	 xl_iic_stop(GT911);
}




uint16_t gt911_read_ID(void)
{
	 uint16_t ID=0;
	 uint16_t middle;
     xl_iic_start(GT911);
     xl_iic_write_byte(GT911,0x28);
     xl_iic_wait_ack(GT911);
	 xl_iic_write_byte(GT911,0x81);/*发送高位寄存器地址*/
	 xl_iic_wait_ack(GT911);
	 xl_iic_write_byte(GT911,0x40);/*发送低位寄存器地址*/
	 xl_iic_wait_ack(GT911);
	 xl_iic_stop(GT911);
	
	 xl_iic_start(GT911);
	 xl_iic_write_byte(GT911,0x29);
     xl_iic_wait_ack(GT911);
	 ID=xl_iic_read_byte(GT911);
	 xl_iic_ack(GT911);
	 middle=xl_iic_read_byte(GT911);
	 ID=ID+(middle<<8);
	 xl_iic_nack(GT911);
	 xl_iic_stop(GT911);
	
	return ID;
	
}
