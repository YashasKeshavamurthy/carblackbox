
#include "matrix_keypad.h"

/* Keypad mapping */
static const unsigned char key_map[4][3] =
{
    {MK_SW1, MK_SW2, MK_SW3},
    {MK_SW4, MK_SW5, MK_SW6},
    {MK_SW7, MK_SW8, MK_SW9},
    {MK_SW10, MK_SW11, MK_SW12}
};

/* Initialize Matrix Keypad */
void init_matrix_keypad(void)
{
    /* RB0-RB2: Output columns */
    /* RB4-RB7: Input rows */
    MATRIX_KEYPAD_PORT_DIR = 0xF0;

    MATRIX_KEYPAD_PORT = 0x07;

    /* Enable PORTB weak pull-ups */
    OPTION_REGbits.RBPU = 0;
}

/* Scan Matrix Keypad */
unsigned char scan_matrix_keypad(void)
{
    unsigned char row, col;

    for (col = 0; col < 3; col++)
    {
        /* Set all columns HIGH */
        MATRIX_KEYPAD_PORT = 0x07;

        /* Make selected column LOW */
        MATRIX_KEYPAD_PORT &= ~(1 << col);

        __delay_us(50);

        for (row = 0; row < 4; row++)
        {
            if (!(MATRIX_KEYPAD_PORT & (1 << (row + 4))))
            {
                return key_map[row][col];
            }
        }
    }

    return 0xFF;
}

/* Read Matrix Keypad with Debouncing */
unsigned char read_matrix_keypad(unsigned char mode)
{
    static unsigned char key;
    static unsigned char prev_key = 0xFF;

    key = scan_matrix_keypad();

    if (mode == STATE)
    {
        if (key != 0xFF && prev_key == 0xFF)
        {
            __delay_ms(20);

            if (scan_matrix_keypad() == key)
            {
                prev_key = key;
                return key;
            }
        }

        if (key == 0xFF)
        {
            prev_key = 0xFF;
        }
    }
    else if (mode == LEVEL)
    {
        if (key != 0xFF)
        {
            __delay_ms(20);

            if (scan_matrix_keypad() == key)
            {
                return key;
            }
        }
    }

    return 0xFF;
}
