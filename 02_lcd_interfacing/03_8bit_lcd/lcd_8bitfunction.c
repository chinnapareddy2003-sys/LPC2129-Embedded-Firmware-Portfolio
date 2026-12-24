#include "header.h"

void lcd_data(unsigned char data)
{
IOCLR0=0x7ff;
IOSET0=data;
IOSET0=1<<8;
IOCLR0=1<<9;
IOSET0=1<<10;
delay_ms(2);
IOCLR0=1<<10;
}
void lcd_cmd(unsigned char cmd)
{
IOCLR0=0x7ff;
IOSET0=cmd;
IOSET0=1<<8;
IOCLR0=1<<9;
IOSET0=1<<10;
delay_ms(2);
IOCLR0=1<<10;
}
void lcd_init()
{
IODIR0=0X7ff;
PINSEL0=0X0;
lcd_cmd(0x38);
lcd_cmd(0x0e);
}

void print_str(const char *ptr)
{
    while (*ptr != '\0')
    {
        lcd_data(*ptr++);
    }
}

void print_int_4digit(int num)
{
    lcd_data((num / 1000) + '0');         // Thousands place
    lcd_data(((num / 100) % 10) + '0');   // Hundreds place
    lcd_data(((num / 10) % 10) + '0');    // Tens place
    lcd_data((num % 10) + '0');           // Units place
}

void load_custom_char(void)
{
    unsigned char heart[8] = {0x00, 0x0A, 0x1F, 0x1F, 0x0E, 0x04, 0x00, 0x00};
    int i;

    lcd_cmd(0x40);                        // Set CGRAM address to slot 0
    for (i = 0; i < 8; i++)
    {
        lcd_data(heart[i]);               // Write 8 rows of pixel data
    }
    lcd_cmd(0x80);                        // Return cursor back to DDRAM
}
