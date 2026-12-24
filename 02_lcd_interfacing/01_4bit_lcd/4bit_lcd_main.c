#include "header.h"

int main()
{
    int count = 0;

    PINSEL0 = 0x00000000;
    PINSEL1 = 0x00000000;

    lcd_init();
    lcd_cgram();

    lcd_cmd(0x80);
    lcd_string("4-BIT LCD ");
    lcd_data(0x00);

    delay_ms(500);

    while (1)
    {
        lcd_cmd(0xC0);
        lcd_string("Count: ");
        lcd_integer(count);
        lcd_string("    ");

        delay_ms(500);

        count++;
        if (count > 9999)
        {
            count = 0;
        }
    }
}
