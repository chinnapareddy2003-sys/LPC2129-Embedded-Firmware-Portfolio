#include "header.h"

#define ROW_MASK  (0x0F << 16)   // P0.16 - P0.19 (Outputs)
#define COL_MASK  (0x0F << 20)   // P0.20 - P0.23 (Inputs)

const unsigned char keypad_lut[4][4] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

unsigned char keypad_scan(void)
{
    unsigned char row, col;
    unsigned int col_val;

    while (1)
    {
        for (row = 0; row < 4; row++)
        {
            IOSET0 = ROW_MASK;                 // all rows HIGH
            IOCLR0 = (1 << (16 + row));        // current row LOW

            delay_ms(2);                   
					
            col_val = (IOPIN0 & COL_MASK) >> 20;

            if (col_val != 0x0F)               // Key press detected
            {
                delay_ms(20);                  
                col_val = (IOPIN0 & COL_MASK) >> 20;

                if (col_val != 0x0F)
                {
                    if      (col_val == 0x0E) col = 0; // P0.20 LOW
                    else if (col_val == 0x0D) col = 1; // P0.21 LOW
                    else if (col_val == 0x0B) col = 2; // P0.22 LOW
                    else if (col_val == 0x07) col = 3; // P0.23 LOW
                    else continue;

                    while (((IOPIN0 & COL_MASK) >> 20) != 0x0F); // Wait for key release
                    delay_ms(20);

                    return keypad_lut[row][col];
                }
            }
        }
    }
}
