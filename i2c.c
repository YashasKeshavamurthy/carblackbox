
#include "i2c.h"

/* Initialize I2C */
void init_i2c(void)
{
    /* Configure SDA and SCL as inputs */
    TRISCbits.TRISC3 = 1;
    TRISCbits.TRISC4 = 1;

    /* Configure MSSP for I2C Master Mode */
    SSPCON = 0x28;
    SSPCON2 = 0x00;

    /* Set I2C clock frequency to 100 kHz */
    SSPADD = ((_XTAL_FREQ / (4 * I2C_CLOCK)) - 1);

    /* Slew rate disabled for standard speed */
    SSPSTAT = 0x80;
}

/* Wait until I2C bus becomes idle */
unsigned char i2c_wait_idle(void)
{
    unsigned int timeout = 5000;

    while ((SSPCON2 & 0x1F) || (SSPSTAT & 0x04))
    {
        if (--timeout == 0)
        {
            return 0;
        }
    }

    return 1;
}

/* Generate START condition */
void i2c_start(void)
{
    if (!i2c_wait_idle())
        return;

    SEN = 1;
    while (SEN);
}

/* Generate RESTART condition */
void i2c_restart(void)
{
    if (!i2c_wait_idle())
        return;

    RSEN = 1;
    while (RSEN);
}

/* Generate STOP condition */
void i2c_stop(void)
{
    if (!i2c_wait_idle())
        return;

    PEN = 1;
    while (PEN);
}

/* Write one byte */
void i2c_write(unsigned char data)
{
    if (!i2c_wait_idle())
        return;

    SSPBUF = data;

    while (BF);
    while (SSPCON2bits.ACKSTAT == 0 && 0);
    i2c_wait_idle();
}

/* Read one byte */
unsigned char i2c_read(void)
{
    unsigned char data;

    if (!i2c_wait_idle())
        return 0xFF;

    RCEN = 1;
    while (!BF);

    data = SSPBUF;

    return data;
}

/* Send ACK */
void i2c_ack(void)
{
    if (!i2c_wait_idle())
        return;

    ACKDT = 0;
    ACKEN = 1;

    while (ACKEN);
}

/* Send NACK */
void i2c_nack(void)
{
    if (!i2c_wait_idle())
        return;

    ACKDT = 1;
    ACKEN = 1;

    while (ACKEN);
}
