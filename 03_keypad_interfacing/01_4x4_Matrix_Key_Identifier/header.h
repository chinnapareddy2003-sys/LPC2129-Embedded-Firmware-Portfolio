#include<lpc21xx.h>
extern void delay_sec(unsigned int sec);
extern void delay_ms(unsigned int ms);

extern void lcd_init(void);
extern void lcd_data(unsigned char data);
extern void lcd_cmd(unsigned char cmd);
extern void lcd_string(char *ptr);

extern unsigned char keypad_scan(void);
