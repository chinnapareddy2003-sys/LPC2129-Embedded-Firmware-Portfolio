#include <lpc21xx.h>
#include "header.h"

int main(void)
{
    int i;              // Declared at the top for C89 compatibility
    IODIR0 = 0xFF;      // Configure P0.0 - P0.7 as outputs
    IOSET0 = 0xFF;      // Turn all active-low LEDs OFF initially

    while (1)
    {
        for (i = 0; i < 8; i++)   // Sequentially turn ON LEDs P0.0 to P0.7
        {
            IOCLR0 = (1 << i);
            delay_ms(50);
        }

        
        IOSET0 = 0xFF;   // Turn all LEDs OFF before restarting
        delay_ms(50);
    }
}
