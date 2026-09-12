/**
  ******************************************************************************
  * @file    ds1302.c
  * @author  liqinghua <liqinghuaxx@163.com>
  * @version V1.0.0
  * @date    2026-09-06
  * @brief   DS1302驱动模块
  *
  * @copyright (c) 2026 liqinghua
  * 
  * Permission is hereby granted, free of charge, to any person obtaining a copy
  * of this software and associated documentation files (the "Software"), to deal
  * in the Software without restriction, including without limitation the rights
  * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
  * copies of the Software, and to permit persons to whom the Software is
  * furnished to do so, subject to the following conditions:

  * The above copyright notice and this permission notice shall be included in all
  * copies or substantial portions of the Software.

  * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
  * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
  * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
  * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
  * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
  * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
  * SOFTWARE.
  *
  * @details 
  *          本模块实现基于GPIO的DS1302通信，支持多个DS1302。
  *          支持的功能：
  *          - DS1302初始化
  *          - DS1302时钟引脚控制（高电平、低电平）
  *          - 单字节读写DS1302的字节
  *          - 多字节读写DS1302的字节        
  *          需要先调用 ds1302_init 初始化引脚等配置
  * @warning  还未做比较详尽的验证，后续可能会有版本更新，建议在使用前仔细阅读代码，确保符合您的需求。
  */ 
#include "ds1302.h"
 
/* User Config Start*/
#include "bsp_delay.h"

#define CLK_PORT_CLK  (RCC_APB2Periph_GPIOA)
#define CLK_PORT  GPIOA
#define CLK_PIN   GPIO_Pin_0

#define DATA_PORT_CLK  (RCC_APB2Periph_GPIOA)
#define DATA_PORT GPIOA
#define DATA_PIN  GPIO_Pin_1

#define RST_PORT_CLK  (RCC_APB2Periph_GPIOA)
#define RST_PORT  GPIOA
#define RST_PIN   GPIO_Pin_2

/**
 * @brief  初始化DS1302的GPIO引脚
 * @param  None
 * @retval None
 */
static void ds1302_gpio_init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(CLK_PORT_CLK, ENABLE);
	RCC_APB2PeriphClockCmd(DATA_PORT_CLK,ENABLE);
	RCC_APB2PeriphClockCmd(RST_PORT_CLK, ENABLE);
	
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Pin = CLK_PIN;
    GPIO_Init(CLK_PORT, &GPIO_InitStructure);
	
    GPIO_InitStructure.GPIO_Pin = DATA_PIN;
    GPIO_Init(DATA_PORT, &GPIO_InitStructure);
	
    GPIO_InitStructure.GPIO_Pin = RST_PIN;
    GPIO_Init(RST_PORT, &GPIO_InitStructure);
}

/**
 * @brief  设置DS1302的时钟引脚输出状态
 * @param  state: 0 - 低电平, 1 - 高电平
 * @retval None
 */
static void ds1302_set_clk_output(uint8_t state)
{
    if(state)
    {
        GPIO_SetBits(CLK_PORT,CLK_PIN);
    }
    else
    {
        GPIO_ResetBits(CLK_PORT,CLK_PIN);
    }
}

/**
 * @brief  设置DS1302的数据引脚模式
 * @param  mode: 0 - 输入, 1 - 输出
 * @retval None
 */
static void ds1302_set_data_gpio_mode(uint8_t mode)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    if (mode == 0)
    { 
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
        GPIO_InitStructure.GPIO_Pin = DATA_PIN;
        GPIO_Init(DATA_PORT, &GPIO_InitStructure);
    }
    else
    { 
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
        GPIO_InitStructure.GPIO_Pin   = DATA_PIN;
        GPIO_Init(DATA_PORT, &GPIO_InitStructure);
    }   
}

/**
 * @brief  设置DS1302的数据引脚输出状态
 * @param  state: 0 - 低电平, 1 - 高电平
 * @retval None
 */
static void ds1302_set_data_output(uint8_t state)
{
    if(state)
    {
        GPIO_SetBits(DATA_PORT,DATA_PIN);
    }
    else
    {
        GPIO_ResetBits(DATA_PORT,DATA_PIN);
    }
}

/**
 * @brief  获取DS1302的数据引脚输入状态
 * @param  None
 * @retval 0 - 低电平, 1 - 高电平
 */
static uint8_t ds1302_get_data_input(void)
{
    return GPIO_ReadInputDataBit(DATA_PORT,DATA_PIN);
}

/**
 * @brief  设置DS1302的复位引脚输出状态
 * @param  state: 0 - 低电平, 1 - 高电平
 * @retval None
 */
static void ds1302_set_rst_output(uint8_t state)
{
    if(state)
    {
        GPIO_SetBits(RST_PORT,RST_PIN);
    }
    else
    {
        GPIO_ResetBits(RST_PORT,RST_PIN);
    }
} 

/**
 * @brief  延时指定的微秒数
 * @param  xus: 微秒数
 * @retval None
 */
static void ds1302_delay_us(u8 xus)
{
    delay_us(xus);
} 
/* User Config End*/ 
  
/**
 * @brief  写入DS1302的字节
 * @param  w_addr: 写入地址
 * @param  w_byte: 要写入的字节
 * @retval None
 */
static void ds1302_write_byte(uint8_t w_addr, uint8_t w_byte)
{
    uint8_t i = 0;
    uint8_t w_addr_temp = w_addr;
    uint8_t w_byte_temp = w_byte;
    ds1302_set_data_gpio_mode(1); 
    ds1302_set_rst_output(0); 
    ds1302_set_clk_output(0); 
    ds1302_set_rst_output(1);
    //RST 到CLK 建立，最大大概 4us, 所以这里延时 4us, 
    ds1302_delay_us(4); 
    for(i = 0; i < 8; i++)
    {
        ds1302_set_data_output((w_addr_temp) & (0x01));
        ds1302_delay_us(1);
        w_addr_temp >>= 1;
        ds1302_set_clk_output(1);  
        ds1302_delay_us(1);
        ds1302_set_clk_output(0); 
    } 
    for(i = 0; i < 8; i++)
    { 
        ds1302_set_data_output((w_byte_temp) & (0x01));
        ds1302_delay_us(1);
        w_byte_temp >>= 1;
        ds1302_set_clk_output(1); 
        ds1302_delay_us(1);
        ds1302_set_clk_output(0);
        ds1302_delay_us(1);
    }
    // rst 最后拉低前应该在 clk 拉高后等待最大 240 ns 然后 rst 拉低
    // 但是我在前面已经延时了 1us，所以这里不需要延时
    ds1302_set_rst_output(0); 
    // rst 低电平应该最多保持 4ns ，但是怎么也够了，不用多余操作
}

/**
 * @brief  向DS1302写入多个字节
 * @param  w_addr: 写入地址
 * @param  w_byte: 要写入的字节指针
 * @param  w_len: 写入长度
 * @retval None
 */
static void ds1302_write_bytes(uint8_t w_addr, const uint8_t w_byte[],uint8_t w_len)
{
    uint8_t i = 0,j = 0;
    uint8_t w_addr_temp = w_addr;
    uint8_t w_byte_temp = w_byte[i];
    ds1302_set_data_gpio_mode(1); 
    ds1302_set_rst_output(0); 
    ds1302_set_clk_output(0); 
    ds1302_set_rst_output(1);
    //RST 到CLK 建立，最大大概 4us, 所以这里延时 4us, 
    ds1302_delay_us(4); 
    for(i = 0; i < 8; i++)
    {
        ds1302_set_data_output((w_addr_temp) & (0x01));
        ds1302_delay_us(1);
        w_addr_temp >>= 1;
        ds1302_set_clk_output(1);  
        ds1302_delay_us(1);
        ds1302_set_clk_output(0); 
    } 
    for(i = 0; i < w_len; i++)
    { 
        w_byte_temp = w_byte[i];
        for(j = 0; j < 8; j++)
        { 
            ds1302_set_data_output((w_byte_temp) & (0x01));
            ds1302_delay_us(1);
            w_byte_temp >>= 1;
            ds1302_set_clk_output(1); 
            ds1302_delay_us(1);
            ds1302_set_clk_output(0);
            ds1302_delay_us(1);
        }
    }
    // rst 最后拉低前应该在 clk 拉高后等待最大 240 ns 然后 rst 拉低
    // 但是我在前面已经延时了 1us，所以这里不需要延时
    ds1302_set_rst_output(0); 
    // rst 低电平应该最多保持 4ns ，但是怎么也够了，不用多余操作
}

/**
 * @brief  从DS1302读取字节
 * @param  r_addr: 读取地址
 * @param  r_byte: 读取到的字节指针
 * @retval None
 */
static void ds1302_read_byte(uint8_t r_addr, uint8_t *r_byte)
{
    uint8_t read_data_temp = 0;
    uint8_t r_addr_temp = r_addr | 0x01;
    uint8_t i = 0;
    if(r_byte == NULL)
    {
        return;
    }

    ds1302_set_data_gpio_mode(1); 
    ds1302_set_rst_output(0); 
    ds1302_set_clk_output(0); 
    ds1302_set_rst_output(1);
    //RST 到CLK 建立，最大大概 4us, 所以这里延时 4us, 
    ds1302_delay_us(4);
    
    for(i = 0; i < 8; i++)
    { 
        ds1302_set_data_output((r_addr_temp) & (0x01));
        ds1302_delay_us(1);
        r_addr_temp >>= 1;
        ds1302_set_clk_output(1); 
        // clk 上升后，数据应该保持最大 280ns, 所以这里延时 1us, 确保数据稳定
        ds1302_delay_us(1);
        ds1302_set_clk_output(0); 
    }  

    ds1302_set_data_gpio_mode(0);
    ds1302_delay_us(1); 
    // clk 下降沿到数据准备好，最大大概800ns, 所以这里延时 1us, 确保数据准备好
    for(i = 0; i < 8; i++)
    {  
		read_data_temp=read_data_temp>>1;//读数据变量
		if(ds1302_get_data_input())    //IO=1
		{
			read_data_temp=read_data_temp|0x80;
		}
		else     //IO=0
		{
			read_data_temp=read_data_temp&0x7f;
		} 
        ds1302_delay_us(1);
        ds1302_set_clk_output(1); 
        ds1302_delay_us(1);
        ds1302_set_clk_output(0); 
        ds1302_delay_us(1);
        // clk 下降沿到数据准备好，最大大概800ns, 所以这里延时 1us, 确保数据准备好
    }
    ds1302_set_rst_output(0); 
    ds1302_set_clk_output(1); 
    // rst 最后拉低时应该延时 280ns 后把 data IO 变成 高阻 但是这个应该开漏使用
    ds1302_set_data_gpio_mode(1);
    ds1302_set_data_output(1);
    *r_byte = read_data_temp;
}

/**
 * @brief  从DS1302读取多个字节
 * @param  r_addr: 读取地址
 * @param  r_byte: 读取到的字节指针
 * @param  r_len: 读取长度
 * @retval None
 */
static void ds1302_read_bytes(uint8_t r_addr, uint8_t *r_byte, uint8_t r_len)
{
    uint8_t read_data_temp = 0;
    uint8_t r_addr_temp = r_addr | 0x01;
    uint8_t i = 0,j = 0;
    if(r_byte == NULL)
    {
        return;
    }

    ds1302_set_data_gpio_mode(1); 
    ds1302_set_rst_output(0); 
    ds1302_set_clk_output(0); 
    ds1302_set_rst_output(1);
    //RST 到CLK 建立，最大大概 4us, 所以这里延时 4us, 
    ds1302_delay_us(4);
    
    for(i = 0; i < 8; i++)
    { 
        ds1302_set_data_output((r_addr_temp) & (0x01));
        ds1302_delay_us(1);
        r_addr_temp >>= 1;
        ds1302_set_clk_output(1); 
        // clk 上升后，数据应该保持最大 280ns, 所以这里延时 1us, 确保数据稳定
        ds1302_delay_us(1);
        ds1302_set_clk_output(0); 
    }  

    ds1302_set_data_gpio_mode(0);
    ds1302_delay_us(1); 
    // clk 下降沿到数据准备好，最大大概800ns, 所以这里延时 1us, 确保数据准备好

    for(i = 0; i < r_len; i++)
    {
        read_data_temp = 0;
        for(j = 0; j < 8; j++)
        {  
            read_data_temp=read_data_temp>>1;//读数据变量
            if(ds1302_get_data_input())    //IO=1
            {
                read_data_temp=read_data_temp|0x80;
            }
            else     //IO=0
            {
                read_data_temp=read_data_temp&0x7f;
            } 
            ds1302_delay_us(1);
            ds1302_set_clk_output(1); 
            ds1302_delay_us(1);
            ds1302_set_clk_output(0); 
            ds1302_delay_us(1);
            // clk 下降沿到数据准备好，最大大概800ns, 所以这里延时 1us, 确保数据准备好
        }
        *r_byte = read_data_temp;
        r_byte++;
    }
    ds1302_set_rst_output(0); 
    ds1302_set_clk_output(1); 
    // rst 最后拉低时应该延时 280ns 后把 data IO 变成 高阻 但是这个应该开漏使用
    ds1302_set_data_gpio_mode(1);
    ds1302_set_data_output(1);
    
}

/**
 * @brief  初始化DS1302
 * @param  None
 * @retval None
 */
void ds1302_init(void)
{
    ds1302_gpio_init();
    ds1302_set_data_gpio_mode(1);
    ds1302_set_clk_output(0);
    ds1302_set_data_output(0);
    ds1302_set_rst_output(0);
	ds1302_write_byte(DS1302_CONTROL_ADDR,0x00);//WP=0 允许数据写入DS1302
    ds1302_write_byte(DS1302_TRICKLE_ADDR,0x00);//关闭充电 
    ds1302_write_byte(DS1302_CONTROL_ADDR,0X80);//开启保护 WP=1
}

/**
 * @brief  十进制转换为BCD
 * @param  dec: 十进制数
 * @retval BCD数
 */
static uint8_t dec_to_bcd(uint8_t dec) 
{
    return ((dec / 10) << 4) | (dec % 10);
}

/**
 * @brief  BCD转换为十进制
 * @param  bcd: BCD数
 * @retval 十进制数
 */
static uint8_t bcd_to_dec(uint8_t bcd) 
{
    return ((bcd >> 4) * 10) + (bcd & 0x0F);
}
 
/**
 * @brief  使能写
 * @param  None
 * @retval None
 */
static void ds1302_write_enable(void) 
{
    uint8_t ctrl;
    ds1302_read_byte(DS1302_CONTROL_ADDR, &ctrl);
    ctrl &= ~(1 << 7);   // WP = 0
    ds1302_write_byte(DS1302_CONTROL_ADDR, ctrl);
}

/**
 * @brief  禁用写 
 * @param  None
 * @retval None
 */
static void ds1302_write_disable(void) 
{
    uint8_t ctrl;
    ds1302_read_byte(DS1302_CONTROL_ADDR, &ctrl);
    ctrl |= (1 << 7);    // WP = 1
    ds1302_write_byte(DS1302_CONTROL_ADDR, ctrl);
}

/**
 * @brief  获取DS1302的时间
 * @param  dt: 时间结构体指针
 * @retval 0 - 成功, -1 - 失败
 */
int8_t ds1302_get_datetime(ds1302_datetime_t *dt) 
{
    if (dt == NULL) return -1;

    uint8_t sec, min, hour, day, mon, dow, year;
    uint8_t read_data[7] = {0};

#if CLOCK_USE_MULTI_BYTE_READ_WRITE
    ds1302_read_bytes(DS1302_CLOCK_ADDR, read_data, 7); 
#else
    ds1302_read_byte(DS1302_SEC_ADDR, &read_data[0]);
    ds1302_read_byte(DS1302_MIN_ADDR, &read_data[1]);
    ds1302_read_byte(DS1302_HOUR_ADDR, &read_data[2]);
    ds1302_read_byte(DS1302_DAY_ADDR, &read_data[3]);
    ds1302_read_byte(DS1302_MONTH_ADDR, &read_data[4]);
    ds1302_read_byte(DS1302_DAYOFWEEK_ADDR, &read_data[5]);
    ds1302_read_byte(DS1302_YEAR_ADDR, &read_data[6]);
#endif 
    sec = read_data[0];
    min = read_data[1];
    hour = read_data[2];
    day = read_data[3];
    mon = read_data[4];
    dow = read_data[5];
    year = read_data[6];

    dt->second = bcd_to_dec(sec & 0x7F);
    dt->minute = bcd_to_dec(min);
    dt->day    = bcd_to_dec(day);
    dt->month  = bcd_to_dec(mon);
    dt->day_of_week = bcd_to_dec(dow);
    dt->year   = bcd_to_dec(year);

    /* 处理小时格式 */
    if (hour & 0x80) {  // 12小时制
        dt->hour_format = 1;
        dt->am_pm = (hour & 0x20) ? 1 : 0;        // bit5=1表示PM
        dt->hour = bcd_to_dec(hour & 0x1F);       // 低5位为1~12
    } else {  // 24小时制
        dt->hour_format = 0;
        dt->am_pm = 0;    // 无意义，置0
        dt->hour = bcd_to_dec(hour & 0x3F);       // 低6位为0~23
    }

    return 0;
}

/**
 * @brief  设置DS1302的时间
 * @param  dt: 时间结构体指针
 * @retval  0 - 成功, -1 - 失败, 
 * @retval -2 - 非法值
 * @retval -3 - 非法值
 */
int8_t ds1302_set_datetime(const ds1302_datetime_t *dt) 
{
    uint8_t hour_reg;
    uint8_t sec;
    uint8_t data[7] = {0};

    if (dt == NULL) 
    {
        return -1;
    }
 
    if (dt->hour_format == 1) {  // 12小时制
        // 检查小时范围1~12
        if (dt->hour < 1 || dt->hour > 12) {
            return -2; // 非法值
        }
        hour_reg = dec_to_bcd(dt->hour) & 0x1F;   // 低5位
        hour_reg |= 0x80;                         // bit7=1表示12H
        if (dt->am_pm) hour_reg |= 0x20;          // PM则置bit5
        else hour_reg &= ~0x20;                   // AM则清bit5
    } else {  // 24小时制
        if (dt->hour > 23){
            return -3; // 非法值
        }
        hour_reg = dec_to_bcd(dt->hour) & 0x3F;   // 低6位
        hour_reg &= ~0x80;                        // bit7=0表示24H
        // bit6保留为0，bit5是小时的十位（20~23），由BCD自动包含
    }

    ds1302_write_enable(); 
    /* 秒（CH位清零启动时钟） */
    sec = dec_to_bcd(dt->second) & 0x7F;

    data[0] = sec;
    data[1] = dec_to_bcd(dt->minute) & 0x7F;
    data[2] = hour_reg;
    data[3] = dec_to_bcd(dt->day) & 0x3F;
    data[4] = dec_to_bcd(dt->month) & 0x1F;
    data[5] = dec_to_bcd(dt->day_of_week) & 0x0F;
    data[6] = dec_to_bcd(dt->year);

#if CLOCK_USE_MULTI_BYTE_READ_WRITE
    ds1302_write_bytes(DS1302_CLOCK_ADDR, data, 7);
#else
    ds1302_write_byte(DS1302_SEC_ADDR, data[0]);
    ds1302_write_byte(DS1302_MIN_ADDR, data[1]);
    ds1302_write_byte(DS1302_HOUR_ADDR, data[2]);
    ds1302_write_byte(DS1302_DAY_ADDR, data[3]);
    ds1302_write_byte(DS1302_MONTH_ADDR, data[4]);
    ds1302_write_byte(DS1302_DAYOFWEEK_ADDR, data[5]);
    ds1302_write_byte(DS1302_YEAR_ADDR, data[6]);
#endif

    ds1302_write_disable();
    return 0;
}

/**
 * @brief  设置DS1302的时钟是否停止
 * @param  halt: 0=继续运行, 1=停止运行
 * @retval None
 */
void ds1302_set_clock_halt(uint8_t halt) 
{
    uint8_t sec;
    ds1302_read_byte(DS1302_SEC_ADDR, &sec);
    if (halt) sec |= 0x80;
    else      sec &= 0x7F;
    ds1302_write_enable();
    ds1302_write_byte(DS1302_SEC_ADDR, sec);
    ds1302_write_disable();
}

/**
 * @brief  获取DS1302的时钟是否停止
 * @param  None
 * @retval 0 - 继续运行, 1 - 停止运行
 */
uint8_t ds1302_get_clock_halt(void) 
{
    uint8_t sec;
    ds1302_read_byte(DS1302_SEC_ADDR, &sec);
    return (sec >> 7) & 0x01;
}
 /**
 * @brief  设置DS1302的小时格式
 * @param  format: 0=24小时制, 1=12小时制
 * @retval None
 */
void ds1302_set_hour_format(uint8_t format) 
{
    uint8_t hour;
    uint8_t hour24, am_pm;
    uint8_t hour_reg;

    ds1302_read_byte(DS1302_HOUR_ADDR, &hour);  

    /* 第一步：按芯片"当前"格式还原成24小时制数值 */
    if (hour & 0x80) {                       // 当前是12小时制
        hour24 = bcd_to_dec(hour & 0x1F) % 12;   // 1~12 -> 0~11
        if (hour & 0x20) hour24 += 12;           // PM +12
    } else {                                 // 当前是24小时制
        hour24 = bcd_to_dec(hour & 0x3F);
    }

    /* 第二步：按目标格式构造寄存器值 */ 
    if (format) {                            // 目标12小时制
        am_pm  = (hour24 >= 12) ? 1 : 0;
        hour   = hour24 % 12;
        if (hour == 0) hour = 12;            // 0点=12AM, 12点=12PM
        hour_reg = 0x80 | (am_pm << 5) | dec_to_bcd(hour);
    } else {                                 // 目标24小时制
        hour_reg = dec_to_bcd(hour24) & 0x3F;
    }

    ds1302_write_enable();
    ds1302_write_byte(DS1302_HOUR_ADDR, hour_reg);
    ds1302_write_disable();
}
/**
 * @brief  获取DS1302的小时格式
 * @param  None
 * @retval 0 - 24小时制, 1 - 12小时制
 */
uint8_t ds1302_get_hour_format(void) 
{
    uint8_t hour;
    ds1302_read_byte(DS1302_HOUR_ADDR, &hour);
    return (hour >> 7) & 0x01;
}
/**
 * @brief  获取当前AM/PM（仅在12小时制下有效，返回0=AM, 1=PM）
 * @param  None
 * @retval 0 - AM, 1 - PM
 */
uint8_t ds1302_get_am_pm(void) 
{
    uint8_t hour;
    ds1302_read_byte(DS1302_HOUR_ADDR, &hour);
    if (hour & 0x80) {
        return (hour >> 5) & 0x01; // 12H下bit5为AM/PM
    } else {
        return 0;   // 24H下无AM/PM概念
    }
}
/**
 * @brief  设置DS1302的写保护
 * @param  enable: 0=禁用, 1=启用
 * @retval None
 */
void ds1302_set_write_protect(uint8_t enable) 
{
    if (enable) ds1302_write_disable();
    else        ds1302_write_enable();
}

/**
 * @brief  获取DS1302的写保护
 * @param  None
 * @retval 0 - 禁用, 1 - 启用
 */
uint8_t ds1302_get_write_protect(void) 
{
    uint8_t ctrl;
    ds1302_read_byte(DS1302_CONTROL_ADDR, &ctrl);
    return (ctrl >> 7) & 0x01;
}
/**
 * @brief  设置DS1302的漏流充电
 * @param  tcs: 0xA (1010) 使能漏流充电, 0x0F 禁止漏流充电
 * @param  ds: 0~3 选择漏流充电的二极管数量
 * @param  rs: 0~3 选择漏流充电的电阻值
 * @retval None
 */
void ds1302_set_trickle_charge(uint8_t tcs, uint8_t ds, uint8_t rs) 
{
    // tcs 必须为 0xA (1010) 才使能，否则禁止充电
    // ds: 0~3 (00=禁止, 01=1个二极管, 10=2个二极管, 11=禁止)
    // rs: 0~3 (00=禁止, 01=2kΩ, 10=4kΩ, 11=8kΩ)
    uint8_t reg = ((tcs & 0x0F) << 4) | ((ds & 0x03) << 2) | (rs & 0x03);
    ds1302_write_enable();
    ds1302_write_byte(DS1302_TRICKLE_ADDR, reg);
    ds1302_write_disable();
}

/**
 * @brief  获取DS1302的漏流充电
 * @param  tcs: 0xA (1010) 使能漏流充电, 0x0F 禁止漏流充电
 * @param  ds: 0~3 选择漏流充电的二极管数量
 * @param  rs: 0~3 选择漏流充电的电阻值
 * @retval None
 */
void ds1302_get_trickle_charge(uint8_t *tcs, uint8_t *ds, uint8_t *rs) 
{
    uint8_t reg;
    ds1302_read_byte(DS1302_TRICKLE_ADDR, &reg);
    if (tcs) *tcs = (reg >> 4) & 0x0F;
    if (ds)  *ds  = (reg >> 2) & 0x03;
    if (rs)  *rs  = reg & 0x03;
}

/**
 * @brief  读取DS1302的静态RAM
 * @param  addr: 0~30 RAM地址（0-30）
 * @param  data: 指向存储数据的指针
 * @retval 0 - 成功, 1 - 失败
 */
uint8_t ds1302_read_ram(uint8_t addr, uint8_t *data) 
{
    uint8_t read_addr;
    if (addr > 30 || data == NULL) {
        return 1;
    }
    read_addr = DS1302_RAM_BASE  | ((addr & 0x1F) << 1); // RAM读地址格式
    ds1302_read_byte(read_addr, data);
    return 0;
}

/**
 * @brief  读取DS1302的静态RAM 只能顺序读出
 * @param  data: 指向存储数据的指针
 * @param  len: 要读取的字节数
 * @retval 0 - 成功, 1 - 失败
 */
uint8_t ds1302_read_ram_len(uint8_t *data, uint8_t len) 
{
    ds1302_read_bytes(DS1302_RAM_ADDR, data, len);
    return 0;
}

/**
 * @brief  写入DS1302的静态RAM
 * @param  addr: 0~30 RAM地址（0-30）
 * @param  data: 要写入的数据
 * @retval 0 - 成功, 1 - 失败
 */
uint8_t ds1302_write_ram(uint8_t addr, uint8_t data) 
{
    uint8_t write_addr;
    if (addr > 30) {
        return 1;
    }
    write_addr = DS1302_RAM_BASE  | ((addr & 0x1F) << 1); // RAM写地址格式
    ds1302_write_enable();
    ds1302_write_byte(write_addr, data);
    ds1302_write_disable();
    return 0;
}

/**
 * @brief  写入DS1302的静态RAM  只能顺序写入
 * @param  data: 要写入的数据指针
 * @param  len: 要写入的字节数
 * @retval 0 - 成功, 1 - 失败
 */
uint8_t ds1302_write_ram_len(uint8_t *data, uint8_t len) 
{
    ds1302_write_enable();
    ds1302_write_bytes(DS1302_RAM_ADDR, data, len);
    ds1302_write_disable();
    return 0;
}


