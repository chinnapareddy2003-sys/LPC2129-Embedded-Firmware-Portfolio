#include<lpc21xx.h>
#include"header.h"
void uart0_init(unsigned int baud)
{
      int pclk,result=0;
          if(VPBDIV==0)
               pclk=15000000;
          else if(VPBDIV==1)
               pclk=60000000;
          else if(VPBDIV==2)
               pclk=30000000;
          result=pclk/(16*baud);
          PINSEL0 |= 0x05;
          U0LCR=0X83;
          U0DLL=result&0xFF;
          U0DLM=(result>>8)&0xFF;
          U0LCR=0x03;
}
#define THRE ((U0LSR>>5)&1)
void uart0_tx(unsigned char data)
{
      U0THR=data;
          while(THRE==0);
}
#define RDR (U0LSR&1)
unsigned char uart0_rx(void)
{
          while(RDR==0);
          return U0RBR;
}
void uart0_tx_string(char *ptr)
{
      while(*ptr)
          {
                 uart0_tx(*ptr);
                         ptr++;
          }
}
void uart0_integer(int num)
{
       int i=0,a[10];
           if (num==0)
           {
                 uart0_tx('0');
                         return;
           }
           if(num<0)
           {
                 num=-num;
                         uart0_tx('-');
           }
           i=0;
           while(num>0)
           {
                 a[i]=num%10+48;
                         num=num/10;
                         i++;
           }
           for(i=i-1;i>=0;i--)
           {
                 uart0_tx(a[i]);
           }
}
void uart0_float(float num)
{
     int i;
         float f;
         if(num==0)
         {
               uart0_tx('0');
                   return;
         }
         if(num<0)
         {
               num=-num;
                   uart0_tx('-');
         }
         i=num;
         f=(num-i)*100;
         uart0_integer(i);
         uart0_tx('.');
         uart0_integer(f);
}
