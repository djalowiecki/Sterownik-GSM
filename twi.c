/*
 * twi.c
 *
 *  Created on: 2014-12-30
 *       Autor: Dawid Ja³owiecki
 */
#include <avr/io.h>
#include "twi.h"

void TWI_start()
{
	TWI_CTRL_REG=(1<<TWINT)|(1<<TWSTA)|(1<<TWEN);
	while(!(TWCR & (1<<TWINT)));
}
void TWI_stop()
{
	TWI_CTRL_REG=(1<<TWINT)|(1<<TWEN)|(1<<TWSTO);
}
void TWI_write(uint8_t bajt)
{
	TWI_DATA_REG = bajt;
	TWI_CTRL_REG = (1<<TWINT)|(1<<TWEN);
	while ( !(TWCR&(1<<TWINT)));
}

uint8_t TWI_read(uint8_t ack)
{
	TWI_CTRL_REG = (1<<TWINT)|(ack<<TWEA)|(1<<TWEN);
	while ( !(TWCR & (1<<TWINT)));
	return TWI_DATA_REG;
}

void TWI_write_buf(uint8_t ADD, uint8_t f_byte,uint8_t s_byte)
{
	TWI_start();
	TWI_write(ADD);
	TWI_write(f_byte);
	TWI_write(s_byte);
	TWI_stop();
}
