
#ifndef CLCD_H
#define CLCD_H

#include <xc.h>

/* LCD Configuration */
#define LCD_DATA_PORT       PORTD
#define LCD_DATA_PORT_DIR   TRISD

#define LCD_RS              RC0
#define LCD_RS_DIR          TRISC0

#define LCD_EN              RC1
#define LCD_EN_DIR          TRISC1

#define LCD_RW              RC2
#define LCD_RW_DIR          TRISC2

/* LCD Commands */
#define CLEAR_DISP_SCREEN   0x01
#define RETURN_HOME         0x02
#define MODE_8_BIT          0x38
#define MODE_4_BIT          0x28
#define DISP_ON_AND_CURSOR_OFF 0x0C
#define DISP_ON_AND_CURSOR_ON  0x0E
#define SHIFT_CURSOR_RIGHT  0x06
#define CURSOR_POSITION     0x80

/* LCD Line Positions */
#define LINE1(x) (0x80 + (x))
#define LINE2(x) (0xC0 + (x))

/* LCD Functions */
void init_clcd(void);
void clcd_write(unsigned char byte, unsigned char mode);
void clcd_print(const unsigned char *str, unsigned char addr);
void clcd_putch(unsigned char data, unsigned char addr);
void clear_screen(void);
void clcd_command(unsigned char command);

#endif
