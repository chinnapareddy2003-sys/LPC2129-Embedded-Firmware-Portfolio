
#include <lpc21xx.h>
#include "header.h"

#define UP_KEY    (1 << 8)
#define DOWN_KEY  (1 << 9)

#define KEY1 (IOPIN0 & UP_KEY)
#define KEY2 (IOPIN0 & DOWN_KEY)

int main(void)
{
    unsigned int count = 0;

    uart0_init(9600);

    uart0_tx_string("HEX UP DOWN COUNTER\r\n");
    uart0_tx_string("Count = 0\r\n");

    while(1)
    {
        if(KEY1 == 0)
        {
            delay_ms(20);

            if(KEY1 == 0)
            {
                count++;

                if(count > 15)
                    count = 0;

                uart0_tx_string("Count = ");
                uart0_integer(count);
                uart0_tx_string("\r\n");

                while(KEY1 == 0);

                delay_ms(20);
            }
        }

        if(KEY2 == 0)
        {
            delay_ms(20);

            if(KEY2 == 0)
            {
                if(count == 0)
                    count = 15;
                else
                    count--;

                uart0_tx_string("Count = ");
                uart0_integer(count);
                uart0_tx_string("\r\n");

                while(KEY2 == 0);

                delay_ms(20);
            }
        }
    }
}
