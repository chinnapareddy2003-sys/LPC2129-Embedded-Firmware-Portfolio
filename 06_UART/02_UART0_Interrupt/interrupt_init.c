#include <lpc21xx.h>

unsigned int flag,i=0;
int temp[30];


void Uart0_Handler(void) __irq
{
	unsigned char ch;
	ch=U0RBR;

	if(ch==13)
	{
		temp[i]='\0';
		i=0;
		flag=1;
	}
	else {
		temp[i]=ch;
		i++;
	}
	
	VICVectAddr=0;
}

void Uart0_init_intrr(void)
{
	VICIntSelect=0;
	VICVectCntl1=6|(1<<5);
	VICVectAddr1=(unsigned int)Uart0_Handler;
	VICIntEnable=1<<6;
	U0IER=1;
}
