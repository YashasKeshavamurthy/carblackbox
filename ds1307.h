
#ifndef DS1307_H
#define DS1307_H

#include <xc.h>
#include "i2c.h"

/* DS1307 I2C Address */
#define DS1307_SLAVE_WRITE  0xD0
#define DS1307_SLAVE_READ   0xD1

/* DS1307 Register Addresses */
#define SEC_ADDR            0x00
#define MIN_ADDR            0x01
#define HOUR_ADDR           0x02
#define DAY_ADDR            0x03
#define DATE_ADDR           0x04
#define MONTH_ADDR          0x05
#define YEAR_ADDR           0x06
#define CONTROL_ADDR        0x07

/* RTC Time Structure */
#define RTC_SEC              0
#define RTC_MIN              1
#define RTC_HOUR             2

/* RTC Date Structure */
#define RTC_DAY              3
#define RTC_DATE             4
#define RTC_MONTH            5
#define RTC_YEAR             6

/* DS1307 Functions */
void init_ds1307(void);

unsigned char read_ds1307(unsigned char address);

void write_ds1307(unsigned char address,
                  unsigned char data);

void get_time(void);

void display_time(void);

void get_date(void);

#endif
