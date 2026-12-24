#include "header.h"
int main(void)
{
    int count = 0;
    lcd_init();
    load_custom_char();
    lcd_cmd(0x80);                        
    print_str("LPC2129 LCD ");            
    lcd_data(0x00);                       
    delay_ms(500);
    while (1)
    {   
        lcd_cmd(0xC0);                   
        print_str("Count: ");             
        print_int_4digit(count);         
        delay_ms(500);
        count++;
        if (count > 99)
        {
            count = 0;                    
        }
    }
}
