/*
 * sht.c
 *
 *  Created on: 2015-02-05
 *       Autor: Dawid Ja³owiecki
 */

#include <avr/io.h>
#include <util/delay.h>
#include "sht.h"

uint8_t bufor_sht=0;
uint8_t bufor_sht1=0;
uint8_t bufor_sht_t=0;
uint8_t bufor_sht_t1=0;

void sht_start()
{
	SHT_DATA_OUT;
	SHT_DATA_H;
	_delay_us(T);
	SHT_SCK_H;
	_delay_us(T);
	SHT_DATA_L;
	_delay_us(T);
	SHT_SCK_L;
	_delay_us(T);
	SHT_SCK_H;
	_delay_us(T);
	SHT_DATA_H;
	_delay_us(T);
	SHT_SCK_L;
	_delay_us(T);
}
uint16_t sht_rhum()
{
	bufor_sht=SHT_RHUM;
	uint8_t len=8;
	uint8_t ack;
	uint8_t c;
	uint16_t rhl;
	do
	{
		SHT_DATA_OUT;
		SHT_DATA_L;
		_delay_us(T);
		if((bufor_sht&0x80)==0x80)SHT_DATA_H;
		else SHT_DATA_L;
		SHT_SCK_H;
		SHT_DATA_OUT;
		bufor_sht=bufor_sht<<1;
		_delay_us(T);
		SHT_SCK_L;
		len--;
	}
	while(len>=1);
	SHT_DATA_IN;
	SHT_DATA_H;
	_delay_us(T);
	SHT_SCK_H;
	if(!SHT_DATA_GET)ack=0;
	else ack=1;
	_delay_us(T);
	SHT_SCK_L;
	_delay_ms(80);
	len=8;
	bufor_sht=0;
	bufor_sht1=0;
	do
	{
		SHT_DATA_IN;
		SHT_SCK_H;
		_delay_us(T);
		c=SHT_DATA_GET;
		bufor_sht<<=1;
		if(c)bufor_sht|=1;
		SHT_SCK_L;
		_delay_us(T);
		len--;
	}
	while(len>=1);
	SHT_DATA_OUT;
	SHT_DATA_L;
	SHT_SCK_H;
	_delay_us(T);
	SHT_SCK_L;
	_delay_us(T);
	len=8;
	do
	{
		SHT_DATA_IN;
		SHT_SCK_H;
		_delay_us(T);
		c=SHT_DATA_GET;
		bufor_sht1<<=1;
		if(c)bufor_sht1|=1;
		SHT_SCK_L;
		_delay_us(T);
		len--;
	}
	while(len>=1);
	SHT_DATA_OUT;
	SHT_DATA_H;
	SHT_SCK_H;
	_delay_us(T);
	SHT_SCK_L;
	_delay_us(T);
	rhl=(uint16_t)(bufor_sht<<8)|bufor_sht1;
	return rhl;
}

uint16_t sht_temp()
{
	bufor_sht_t=SHT_TEMP;
	uint8_t len=8;
	uint8_t ack;
	uint8_t c;
	uint16_t temp;
	do
	{
		SHT_DATA_OUT;
		SHT_DATA_L;
		_delay_us(T);
		if((bufor_sht_t&0x80)==0x80)SHT_DATA_H;
		else SHT_DATA_L;
		SHT_SCK_H;
		SHT_DATA_OUT;
		bufor_sht_t=bufor_sht_t<<1;
		_delay_us(T);
		SHT_SCK_L;
		len--;
	}
	while(len>=1);
	SHT_DATA_IN;
	SHT_DATA_H;
	_delay_us(T);
	SHT_SCK_H;
	if(!SHT_DATA_GET)ack=0;
	else ack=1;
	_delay_us(T);
	SHT_SCK_L;
	_delay_ms(320);
	len=8;
	bufor_sht_t=0;
	bufor_sht_t1=0;
	do
	{
		SHT_DATA_IN;
		SHT_SCK_H;
		_delay_us(T);
		c=SHT_DATA_GET;
		bufor_sht_t<<=1;
		if(c)bufor_sht_t|=1;
		SHT_SCK_L;
		_delay_us(T);
		len--;
	}
	while(len>=1);
	SHT_DATA_OUT;
	SHT_DATA_L;
	SHT_SCK_H;
	_delay_us(T);
	SHT_SCK_L;
	_delay_us(T);
	len=8;
	do
	{
		SHT_DATA_IN;
		SHT_SCK_H;
		_delay_us(T);
		c=SHT_DATA_GET;
		bufor_sht_t1<<=1;
		if(c)bufor_sht_t1|=1;
		SHT_SCK_L;
		_delay_us(T);
		len--;
	}
	while(len>=1);
	SHT_DATA_OUT;
	SHT_DATA_H;
	SHT_SCK_H;
	_delay_us(T);
	SHT_SCK_L;
	_delay_us(T);
	temp=(uint16_t)(bufor_sht_t<<8)|bufor_sht_t1;
	return temp;
}

uint16_t humidity(uint16_t rhli)
{

	rhli=(uint16_t)((-2.0468)+(0.0367*rhli)+((-0.0000015955)*(rhli*rhli)));
	return rhli;
}

uint16_t temperature(uint16_t tempi)
{

	tempi=(uint16_t)(-40.1+(0.01*tempi));
	return tempi;
}
