
#ifndef MAIN_H
#define MAIN_H

/* PIC Microcontroller Header */
#include <xc.h>
#include <string.h>
#include <stdio.h>

/* Configuration */
#define _XTAL_FREQ 20000000

/* LCD Header */
#include "clcd.h"

/* Keypad Header */
#include "matrix_keypad.h"

/* I2C Header */
#include "i2c.h"

/* RTC Header */
#include "ds1307.h"

/* EEPROM Header */
#include "external_eeprom.h"

/* Timer Header */
#include "timers.h"

/* UART Header */
#include "uart.h"

/* LCD Line Positions */
#define LINE1(x) (0x80 + (x))
#define LINE2(x) (0xC0 + (x))

/* Event Log Configuration */
#define MAX_LOGS       10
#define LOG_SIZE       10
#define LOG_START_ADDR 0x00

/* Event Names */
#define EVENT_POWER_ON  "ON"
#define EVENT_GEAR_UP   "G_UP"
#define EVENT_GEAR_DOWN "G_DN"
#define EVENT_COLLISION "CRASH"

/* Global Variables */
extern unsigned char clock_reg[3];
extern unsigned char log[11];
extern unsigned char log_pos;
extern unsigned char event_count;
extern unsigned char date_reg[3];

/* Application Functions */
void init_config(void);
void clear_screen(void);
void get_time(void);
void display_time(void);
void log_event(void);
void view_log(void);

/* RTC Functions */
void init_ds1307(void);

/* Delay */
#define DELAY_MS(x) __delay_ms(x)

#endif
