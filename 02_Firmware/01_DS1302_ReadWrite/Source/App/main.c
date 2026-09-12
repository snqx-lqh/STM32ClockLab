#include "stm32f10x.h"
#include "stdio.h"

#include "bsp_usart.h"
#include "bsp_delay.h"
#include "bsp_soft_i2c.h"

#include "oled.h"
#include "ds1302.h"
 
char show_str[16];
 
ds1302_datetime_t ds1302_datetime;
uint8_t ram_data[10];

int main()
{
	uint8_t i = 0;
	uint32_t ram_count = 0;
	ds1302_datetime_t ds1302_datetime_write;

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
	 
	bsp_usart1_init(115200);
	//bsp_usart3_init(115200);
	delay_init();
	
	soft_i2c_init(SOFT_I2C2);
	
	OLED_Init();
	OLED_Clear();
	OLED_Refresh();
	
	ds1302_init();
	
	#if 0
	ds1302_datetime_write.year=26;    /* 00~99 */
    ds1302_datetime_write.month=9;   /* 01~12 */
    ds1302_datetime_write.day=12;     /* 01~31 */
    ds1302_datetime_write.day_of_week=6;/* 1~7 */
    ds1302_datetime_write.hour=9;      
    ds1302_datetime_write.minute=25;  /* 00~59 */
    ds1302_datetime_write.second=0;  /* 00~59 */
    ds1302_datetime_write.hour_format=0;  
    ds1302_set_datetime(&ds1302_datetime_write);
	#endif

	OLED_Clear_Buffer(); 
	OLED_ShowString(0,0,"hello",16,1);
	OLED_Refresh();
	 
	usart1_printf("ds1302 test v1.1\r\n");

	while(1)
	{
		ds1302_get_datetime(&ds1302_datetime);
		ram_count++;
		for(i=0;i<10;i++)
		{
			ds1302_write_ram(i,i+ram_count);
		}
		// for(i=0;i<10;i++)
		// {
		// 	ds1302_read_ram(i,ram_data+i);
		// } 
		ds1302_read_ram_len(ram_data,10);
		if(ram_count % 5 == 0)
		{
			usart1_printf("ram data:\r\n");
			for(i=0;i<10;i++)
			{
				usart1_printf("%d ",ram_data[i]);
			}
			usart1_printf("\r\n");
			usart1_printf("ds1302_datetime:%d %d %d %d %d %d %d\r\n",ds1302_datetime.year,ds1302_datetime.month,ds1302_datetime.day,ds1302_datetime.hour,ds1302_datetime.minute,ds1302_datetime.second,ds1302_datetime.day_of_week);
		}
		

		OLED_Clear_Buffer();  
		sprintf(show_str,"%d %d %d",ds1302_datetime.year,ds1302_datetime.month,ds1302_datetime.day);
		OLED_ShowString(0,0,(uint8_t *)show_str,16,1); 
		sprintf(show_str,"%d %d %d",ds1302_datetime.hour,ds1302_datetime.minute,ds1302_datetime.second);
		OLED_ShowString(0,16,(uint8_t *)show_str,16,1); 
		sprintf(show_str,"%d %d",ds1302_datetime.hour_format,ds1302_datetime.am_pm?1:0);
		OLED_ShowString(0,32,(uint8_t *)show_str,16,1); 
		sprintf(show_str,"%d",ds1302_datetime.day_of_week);
		OLED_ShowString(0,48,(uint8_t *)show_str,16,1); 
		OLED_Refresh();
		delay_ms(100);
	}
    return 0;
}


