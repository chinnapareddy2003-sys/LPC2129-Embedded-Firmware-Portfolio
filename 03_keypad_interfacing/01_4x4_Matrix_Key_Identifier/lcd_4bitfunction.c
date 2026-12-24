#include <lpc21xx.h>
#include "header.h"

void lcd_data(unsigned char data)
{
    IOCLR1 = 0xfe << 16;
    IOSET1 = (data & 0xf0) << 16;
    IOSET1 = 1 << 17;
    IOCLR1 = 1 << 18;
    IOSET1 = 1 << 19;
    delay_ms(2);
    IOCLR1 = 1 << 19;

    IOCLR1 = 0xfe << 16;
    IOSET1 = (data & 0x0f) << 20;
    IOSET1 = 1 << 17;
    IOCLR1 = 1 << 18;
    IOSET1 = 1 << 19;
    delay_ms(2);
    IOCLR1 = 1 << 19;
}

void lcd_cmd(unsigned char cmd)
{
    IOCLR1 = 0xfe << 16;
    IOSET1 = (cmd & 0xf0) << 16;
    IOCLR1 = 1 << 17;
    IOCLR1 = 1 << 18;
    IOSET1 = 1 << 19;
    delay_ms(2);
    IOCLR1 = 1 << 19;

    IOCLR1 = 0xfe << 16;
    IOSET1 = (cmd & 0x0f) << 20;
    IOCLR1 = 1 << 17;
    IOCLR1 = 1 << 18;
    IOSET1 = 1 << 19;
    delay_ms(2);
    IOCLR1 = 1 << 19;
}

void lcd_init()
{
    IODIR1 = 0XFE << 16;
    PINSEL2|=0X0;

    lcd_cmd(0x02);
    lcd_cmd(0x28);
    lcd_cmd(0x0e);
}

void lcd_string(char *ptr)
{
    while (*ptr)
    {
        lcd_data(*ptr);
        ptr++;
    }
}

void lcd_integer(int num)
{
    int a[10], i;

    if (num == 0)
        lcd_data('0');

    if (num < 0)
    {
        num = -num;
        lcd_data('-');
    }

    for (i = 0; num > 0; num /= 10, i++)
        a[i] = num % 10 + 48;

    for (i = i - 1; i >= 0; i++)
        lcd_data(a[i]);
}

unsigned char a[8] = {0x0, 0xA, 0xA, 0x0,0x0, 0x11, 0xE, 0x0};
void lcd_cgram()
{
    lcd_cmd(0x40);

    for (int i = 0; i < 8; i++)
        lcd_data(a[i]);
}
