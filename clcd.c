
#include "clcd.h"

/* Send command or data to LCD */
void clcd_write(unsigned char byte, unsigned char mode)
{
    LCD_RS = mode;
    LCD_RW = 0;

    LCD_DATA_PORT = byte;

    LCD_EN = 1;
    __delay_us(100);
    LCD_EN = 0;

    __delay_ms(2);
}

/* Send LCD command */
void clcd_command(unsigned char command)
{
    clcd_write(command, 0);
}

/* Initialize LCD */
void init_clcd(void)
{
    /* Configure LCD pins as output */
    LCD_DATA_PORT_DIR = 0x00;

    LCD_RS_DIR = 0;
    LCD_EN_DIR = 0;
    LCD_RW_DIR = 0;

    LCD_RS = 0;
    LCD_EN = 0;
    LCD_RW = 0;

    __delay_ms(20);

    /* Initialize in 8-bit mode */
    clcd_command(0x38);
    clcd_command(0x0C);
    clcd_command(0x06);
    clcd_command(0x01);

    __delay_ms(2);
}

/* Display a character */
void clcd_putch(unsigned char data, unsigned char addr)
{
    clcd_command(addr);
    clcd_write(data, 1);
}

/* Display a string */
void clcd_print(const unsigned char *str, unsigned char addr)
{
    clcd_command(addr);

    while (*str != '\0')
    {
        clcd_write(*str, 1);
        str++;
    }
}

/* Clear LCD display */
void clear_screen(void)
{
    clcd_command(0x01);
    __delay_ms(2);
}
