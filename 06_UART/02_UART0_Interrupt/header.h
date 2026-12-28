#include<lpc21xx.h>

extern void uart0_init(unsigned int baud);
extern void uart0_tx(unsigned char data);
extern unsigned char uart0_rx(void);
extern void uart0_tx_string(char *ptr);
extern void uart0_integer(int num);
extern void uart0_float(float num);

extern void Uart0_init_intrr(void);

extern unsigned int flag;
extern int temp[30];
