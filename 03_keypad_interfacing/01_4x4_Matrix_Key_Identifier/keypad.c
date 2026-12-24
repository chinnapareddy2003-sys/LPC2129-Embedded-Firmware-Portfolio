#include "header.h"

#define ROW_MASK  (0x0F << 16)   // P0.16 - P0.19 (Outputs)
#define COL_MASK  (0x0F << 20)   // P0.20 - P0.23 (Inputs)

int main(void)
{
    unsigned char key;

    PINSEL0 = 0x00000000;
    PINSEL1 = 0x00000000;

    IODIR0 |= ROW_MASK;      // Configure Rows as Outputs
    IODIR0 &= ~COL_MASK;     // Configure Columns as Inputs

    lcd_init();

    lcd_cmd(0x80);
    lcd_string("4x4 KEYPAD TEST");

    lcd_cmd(0xC0);
    lcd_string("Key Pressed: ");

    while (1)
    {
        key = keypad_scan();
        lcd_cmd(0xCD);       // Move cursor right after "Key Pressed: "
        lcd_data(key);
    }
}
