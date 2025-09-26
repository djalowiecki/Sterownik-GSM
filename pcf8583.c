/*
 * pcf8583.c
 *
 *  Created on: 2014-12-31
 *       Autor: Dawid Ja³owiecki
 */
#include <avr/io.h>
#include "pcf8583.h"
#include "twi.h"

uint8_t rtc_data_buf[3];	//bufor odczytu danych z RTC

void pcf_read()
{
	uint8_t len=0;
	TWI_start();
	TWI_write(SLA_W_PCF);
	TWI_write(0x02);
	while(len<3)
		{
			TWI_start();
			TWI_write(SLA_R_PCF);
			rtc_data_buf[len]=TWI_read(0);
			len++;
		}
	TWI_stop();
}
void pcf_write(uint8_t sec, uint8_t min,uint8_t godz)
{

	TWI_write_buf(SLA_W_PCF,0x02,sec);
	TWI_write_buf(SLA_W_PCF,0x03,min);
	TWI_write_buf(SLA_W_PCF,0x04,godz);
}






