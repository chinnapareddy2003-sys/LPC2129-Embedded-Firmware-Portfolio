
#include <lpc21xx.h>
#include "header.h"

unsigned char data;

int main(void)
{
    uart0_init(9600);

    uart0_tx_string("UART0 RECEIVING\r\n");
    uart0_tx_string("Enter a character: ");

    while(1)
    {
        data = uart0_rx();

        uart0_tx_string("\r\nReceived character: ");

        uart0_tx(data);

        uart0_tx_string("\r\n");
    }
}
