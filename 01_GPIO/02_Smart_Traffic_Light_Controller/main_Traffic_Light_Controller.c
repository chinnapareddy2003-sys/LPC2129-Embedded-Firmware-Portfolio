#include "lpc21xx.h"
#include "header.h"

int main(void)
{
    unsigned char ped_req = 0;
    unsigned int i;
    IODIR0 = 0x000000FF;

    while (1)
    {
        
        IOCLR0 = 0xFF;
        IOSET0 = 0x0C;
        for (i = 0; i < 50; i++)          
        {
            if ((IOPIN0 & (1 << 16)) == 0)
                ped_req = 1;              //button press
            delay_ms(100);
        }

        IOCLR0 = 0xFF;
        IOSET0 = 0x0A;
        delay_ms(2000);

      // CHECK PEDESTRIAN REQUEST 
        if (ped_req == 1)
        {
            IOCLR0 = 0xFF;
            IOSET0 = 0x49;
            delay_ms(3000);          
            for (i = 0; i < 6; i++)
            {
                IOSET0 = 0x80;            
                IOCLR0 = 0x40;            
                delay_ms(250);

                IOCLR0 = 0x80;           
                IOSET0 = 0x40;            
                delay_ms(250);
            }
            ped_req = 0;                
        }
        IOCLR0 = 0xFF;
        IOSET0 = 0x21;
        for (i = 0; i < 50; i++)          
        {
            if ((IOPIN0 & (1 << 16)) == 0)
                ped_req = 1;
            delay_ms(100);
        }
        IOCLR0 = 0xFF;
        IOSET0 = 0x11;
        delay_ms(2000);
    }
}
