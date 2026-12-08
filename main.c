
#include "main.h"

unsigned char clock_reg[3];
unsigned char log[11];
unsigned char log_pos = 0;
unsigned char event_count = 0;
unsigned char date_reg[3];

void init_config(void)
{
    init_clcd();
    init_matrix_keypad();
    init_i2c();
    init_uart();
    init_timer0();

    /* Initialize external EEPROM and RTC */
    init_ds1307();

    /* Initialize application variables */
    log_pos = 0;
    event_count = 0;
}

void main(void)
{
    unsigned char key;

    init_config();

    /* Display initial screen */
    clcd_print("  CAR BLACK BOX  ", LINE1(0));
    clcd_print("  SYSTEM READY   ", LINE2(0));

    __delay_ms(2000);

    clear_screen();

    while (1)
    {
        get_time();

        clcd_print("TIME:", LINE1(0));
        display_time();

        clcd_print("1.LOG 2.VIEW", LINE2(0));

        key = read_matrix_keypad(STATE);

        if (key == MK_SW1)
        {
            /* Record a new event */
            log_event();
        }
        else if (key == MK_SW2)
        {
            /* Display stored events */
            view_log();
        }
    }
}
