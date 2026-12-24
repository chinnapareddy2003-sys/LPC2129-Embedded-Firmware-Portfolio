#include <lpc21xx.h>

void delay_sec(unsigned int sec)
{
    T0PR = 15000000 - 1;    // Timer zero prescale register
    T0PC = T0TC = 0;        // Timer zero prescale counter, timer zero timer counter
    T0TCR = 1;              // Timer zero timer control register

    while (T0TC < sec);

    T0TCR = 0;              // Timer zero timer control register
}

void delay_ms(unsigned int ms)
{
    T0PR = 15000 - 1;       // Timer zero prescale register
    T0PC = T0TC = 0;         // Timer zero prescale counter, timer zero timer counter
    T0TCR = 1;               // Timer zero timer control register

    while (T0TC < ms);

    T0TCR = 0;               // Timer zero timer control register
}
