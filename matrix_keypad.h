
#ifndef MATRIX_KEYPAD_H
#define MATRIX_KEYPAD_H

#include <xc.h>

/* Matrix Keypad Port Configuration */
#define MATRIX_KEYPAD_PORT       PORTB
#define MATRIX_KEYPAD_PORT_DIR   TRISB

/* Column Pins */
#define MK_COL1 RB2
#define MK_COL2 RB1
#define MK_COL3 RB0

/* Row Pins */
#define MK_ROW1 RB7
#define MK_ROW2 RB6
#define MK_ROW3 RB5
#define MK_ROW4 RB4

/* Keypad Switch Definitions */
#define MK_SW1  1
#define MK_SW2  2
#define MK_SW3  3
#define MK_SW4  4
#define MK_SW5  5
#define MK_SW6  6
#define MK_SW7  7
#define MK_SW8  8
#define MK_SW9  9
#define MK_SW10 10
#define MK_SW11 11
#define MK_SW12 12

/* Keypad Read Modes */
#define STATE 0
#define LEVEL 1

/* Function Declarations */
void init_matrix_keypad(void);
unsigned char scan_matrix_keypad(void);
unsigned char read_matrix_keypad(unsigned char mode);

#endif
