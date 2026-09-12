#ifndef _DS1302_H
#define _DS1302_H

#include "main.h"

/* 寄存器基地址（写地址） */
#define DS1302_SEC_ADDR       0x80
#define DS1302_MIN_ADDR       0x82
#define DS1302_HOUR_ADDR      0x84
#define DS1302_DAY_ADDR       0x86
#define DS1302_MONTH_ADDR     0x88
#define DS1302_DAYOFWEEK_ADDR 0x8A
#define DS1302_YEAR_ADDR      0x8C
#define DS1302_CONTROL_ADDR   0x8E
#define DS1302_TRICKLE_ADDR   0x90
/* RAM基地址 */
#define DS1302_RAM_BASE       0xC0

#define DS1302_CLOCK_ADDR     0xBE   // 时钟多字节读写地址
#define DS1302_RAM_ADDR       0xFE   // RAM多字节读写地址

#define CLOCK_USE_MULTI_BYTE_READ_WRITE 0  // 1=使用多字节读写，0=使用单字节读写

typedef struct
{
    uint8_t year;    /* 00~99 */
    uint8_t month;   /* 01~12 */
    uint8_t day;     /* 01~31 */
    uint8_t day_of_week;/* 1~7 */
    uint8_t hour;      /* 根据 hour_format：24H时为0~23，12H时为1~12 */
    uint8_t minute;  /* 00~59 */
    uint8_t second;  /* 00~59 */
    uint8_t hour_format; // 0=24小时制, 1=12小时制
    uint8_t am_pm;       // 仅在12H下有效，0=AM, 1=PM
}ds1302_datetime_t;
  
void ds1302_init(void);
int8_t ds1302_get_datetime(ds1302_datetime_t *dt);
int8_t ds1302_set_datetime(const ds1302_datetime_t *dt);
void ds1302_set_clock_halt(uint8_t halt) ;
uint8_t ds1302_get_clock_halt(void);
void ds1302_set_hour_format(uint8_t format) ;
uint8_t ds1302_get_hour_format(void);
uint8_t ds1302_get_am_pm(void) ;
void ds1302_set_write_protect(uint8_t enable) ;
uint8_t ds1302_get_write_protect(void) ;
void ds1302_set_trickle_charge(uint8_t tcs, uint8_t ds, uint8_t rs) ;
void ds1302_get_trickle_charge(uint8_t *tcs, uint8_t *ds, uint8_t *rs);
uint8_t ds1302_read_ram(uint8_t addr, uint8_t *data) ;
uint8_t ds1302_read_ram_len(uint8_t *data, uint8_t len) ;
uint8_t ds1302_write_ram(uint8_t addr, uint8_t data) ;
uint8_t ds1302_write_ram_len(uint8_t *data, uint8_t len) ;

#endif

