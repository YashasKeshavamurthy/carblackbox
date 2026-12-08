
#ifndef I2C_H
#define I2C_H

#include <xc.h>

/* I2C Clock Frequency */
#define I2C_CLOCK 100000

/* I2C Control Macros */
#define I2C_START       0x01
#define I2C_RESTART     0x02
#define I2C_STOP        0x04
#define I2C_RECEIVE     0x08
#define I2C_ACK         0x09
#define I2C_NACK        0x0A

/* I2C Status */
#define I2C_WRITE       0
#define I2C_READ        1

/* I2C Function Declarations */
void init_i2c(void);

void i2c_start(void);
void i2c_restart(void);
void i2c_stop(void);

void i2c_write(unsigned char data);
unsigned char i2c_read(void);

void i2c_ack(void);
void i2c_nack(void);

unsigned char i2c_wait_idle(void);

#endif
