#include<lpc21xx.h>
extern void delay_sec(unsigned int sec);
extern void delay_ms(unsigned int ms);

extern void lcd_init(void);
extern void lcd_data(unsigned char data);
extern void lcd_cmd(unsigned char cmd);
extern void load_custom_char(void);
extern void print_int_4digit(int num);
extern void print_str(const char *ptr);
