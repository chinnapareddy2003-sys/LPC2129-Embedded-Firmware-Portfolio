
#include <lpc21xx.h>
#include "header.h"

int main()
{
    int i;

    uart0_init(9600);
    Uart0_init_intrr();

    while(1)
    {
        if(flag == 1)
        {
            flag = 0;

            for(i = 0; temp[i] != '\0'; i++)
            {
                uart0_tx(temp[i]);
            }

            uart0_tx_string("\r\n");
        }
    }
}
