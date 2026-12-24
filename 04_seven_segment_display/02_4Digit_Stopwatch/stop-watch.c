
#include <lpc21xx.h>
#include "header.h"

unsigned int min = 0, sec = 0;
unsigned int i;

int main(void)
{
    uart0_init(9600);

    uart0_tx_string("DIGITAL CLOCK");
    uart0_tx_string("\r\n");

    while(1)
    {
        for(i = 0; i < 125; i++)
        {
            delay_ms(8);
        }

        sec++;

        if(sec == 60)
        {
            sec = 0;
            min++;
        }

        if(min == 100)
        {
            min = 0;
        }

        uart0_tx_string("Time = ");

        uart0_integer(min/10);
        uart0_integer(min%10);

        uart0_tx(':');

        uart0_integer(sec/10);
        uart0_integer(sec%10);

        uart0_tx_string("\r\n");
    }
}
