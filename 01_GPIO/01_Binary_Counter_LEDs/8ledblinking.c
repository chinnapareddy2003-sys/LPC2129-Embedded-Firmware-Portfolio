#include "lpc21xx.h"
#include "header.h"

#define LED_MASK    0x000000FFU       // P0.0 to P0.7
#define BTN_PIN     (1U << 15)        // P0.15 directional toggle switch

int main()
{
	unsigned char count = 0x00;
	unsigned char dir   = 1;          // 1 = Up-count, 0 = Down-count

	PINSEL0 &= ~((0x0000FFFFU) | (3U << 30));  	// Configure P0.0-P0.7 and P0.15 as GPIO (00 in PINSEL0)
	IODIR0 |= LED_MASK; 	// Set P0.0-P0.7 as outputs, P0.15 as input
	IODIR0 &= ~BTN_PIN;
	IOCLR0 = LED_MASK; 	// Clear all LEDs initially

	while (1)
	{
		if ((IOPIN0 & BTN_PIN) == 0) // Check active-low button press on P0.15 with 20 ms debounce
		{
			delay_ms(20);
			if ((IOPIN0 & BTN_PIN) == 0)
			{
				dir ^= 1;                          // Toggle counting direction
				while ((IOPIN0 & BTN_PIN) == 0);   // Wait for button release
				delay_ms(20);
			}
		}

		// Update 8-bit binary output on P0.0-P0.7
		IOCLR0 = LED_MASK;
		IOSET0 = count;

		delay_ms(250);

		// Increment or decrement with 8-bit wrap-around
		if (dir) 
		{
			count++;
   	}
		else
		{
			count--;
		}
	}
}
