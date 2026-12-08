
#include "ds1307.h"
#include "clcd.h"

/* Convert BCD to Decimal */
static unsigned char bcd_to_decimal(unsigned char value)
{
    return ((value >> 4) * 10) + (value & 0x0F);
}

/* Convert Decimal to BCD */
static unsigned char decimal_to_bcd(unsigned char value)
{
    return ((value / 10) << 4) | (value % 10);
}

/* Initialize DS1307 */
void init_ds1307(void)
{
    unsigned char seconds;

    /* Read seconds register */
    seconds = read_ds1307(SEC_ADDR);

    /* Enable oscillator */
    seconds &= 0x7F;

    write_ds1307(SEC_ADDR, seconds);
}

/* Write data into DS1307 register */
void write_ds1307(unsigned char address,
                  unsigned char data)
{
    i2c_start();

    i2c_write(DS1307_SLAVE_WRITE);
    i2c_write(address);
    i2c_write(data);

    i2c_stop();
}

/* Read data from DS1307 register */
unsigned char read_ds1307(unsigned char address)
{
    unsigned char data;

    i2c_start();

    i2c_write(DS1307_SLAVE_WRITE);
    i2c_write(address);

    i2c_restart();

    i2c_write(DS1307_SLAVE_READ);

    data = i2c_read();

    i2c_nack();
    i2c_stop();

    return data;
}

/* Read current time */
void get_time(void)
{
    clock_reg[0] = bcd_to_decimal(
        read_ds1307(SEC_ADDR) & 0x7F);

    clock_reg[1] = bcd_to_decimal(
        read_ds1307(MIN_ADDR) & 0x7F);

    clock_reg[2] = bcd_to_decimal(
        read_ds1307(HOUR_ADDR) & 0x3F);
}

/* Display time on LCD */
void display_time(void)
{
    unsigned char hour;
    unsigned char min;
    unsigned char sec;

    hour = clock_reg[2];
    min = clock_reg[1];
    sec = clock_reg[0];

    clcd_putch((hour / 10) + '0', LINE1(6));
    clcd_putch((hour % 10) + '0', LINE1(7));

    clcd_putch(':', LINE1(8));

    clcd_putch((min / 10) + '0', LINE1(9));
    clcd_putch((min % 10) + '0', LINE1(10));

    clcd_putch(':', LINE1(11));

    clcd_putch((sec / 10) + '0', LINE1(12));
    clcd_putch((sec % 10) + '0', LINE1(13));
}

/* Read date */
void get_date(void)
{
    unsigned char date;
    unsigned char month;
    unsigned char year;

    date = bcd_to_decimal(read_ds1307(DATE_ADDR));
    month = bcd_to_decimal(read_ds1307(MONTH_ADDR));
    year = bcd_to_decimal(read_ds1307(YEAR_ADDR));

    (void)date;
    (void)month;
    (void)year;
}
