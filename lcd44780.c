/*
 * lcd44780.c
 *
 *  Created on: 2015-01-03
 *       Autor: Dawid Ja³owiecki
 */


#include "lcd44780.h"
#include <avr/io.h>
#include <util/delay.h>

void lcd_init()
{
	_delay_ms(100);
	uint8_t zm;
	zm=LCD_FCN|(1<<D);
	LCD_PORT&=~(1<<RS);
	lcd_write(zm);
	_delay_ms(10);
	lcd_write(zm);
	_delay_ms(1);
	lcd_write(zm);
	_delay_ms(1);
	lcd_write(LCD_FCN);
	_delay_ms(1);
	lcd_write_com(LCD_FCN|(1<<N));
	lcd_write_com(LCD_DDR_ADD);
	lcd_write_com(LCD_CLR);
	lcd_write_com(LCD_DSP_ON_OFF|(1<<D_ON_OFF));
}
void lcd_write_com(unsigned char com)
{
	LCD_PORT&=~(1<<RS);
	_delay_ms(1);
	lcd_write(com&0xF0);
	_delay_ms(1);
	lcd_write((com&0x0F)<<4);
}
void lcd_write(unsigned char bajt1)
{
	LCD_PORT|=bajt1&0xF0;
	LCD_PORT|=(1<<ENABLE);
	_delay_ms(1);
	LCD_PORT&=~(1<<ENABLE);
	LCD_PORT=0;
}
void lcd_write_data(unsigned char dana)
{
	unsigned char zm1;
	zm1=dana&0xF0;
	LCD_PORT|=(1<<RS);
	_delay_ms(1);
	lcd_write(zm1);
	LCD_PORT&=~(1<<RS);
	_delay_ms(1);
	zm1=(dana&0x0F)<<4;
	LCD_PORT|=(1<<RS);
	lcd_write(zm1);
	LCD_PORT&=~(1<<RS);
}
