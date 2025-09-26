/*
 * onewire.c
 *
 *  Created on: 2015-01-05
 *       Autor: Dawid Ja³owiecki
 */


#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "onewire.h"

uint8_t onewire_input_pin_state()
{
	return ONEWIRE_GET_IN;
}

uint8_t onewire_ctrl(uint8_t bit)			//funkcja kontroli magistrali 1wire
{
	cli();
	ONEWIRE_DDR_OUT;			//podanie zera na linie 1wire
	_delay_us(1);				//odczekanie 1us
	if(bit)ONEWIRE_DDR_IN;		//jeœli bit=1 zewnêtrzny rezystor ustawia liniê 1wire na 1
	_delay_us(15);				//odczekanie 15us
	if((ONEWIRE_IN&(1<<ONEWIRE_PIN))==0)bit=0; //je¿eli linia 1wire=0 to ustawienie bitu na zero
	_delay_us(60-15);			//odczekanie 60-15us
	if(bit==0)_delay_us(80);	//je¿eli bit=0 to odczekaj 80us
	ONEWIRE_DDR_IN;				//ustawienie linii jako wejœcie
	sei();
	return bit;
}

uint8_t onewire_write_byte (uint8_t bajt)
{
	uint8_t i=8,j;
	do
	{
		j=onewire_ctrl(bajt&1);
		bajt>>=1;
		if(j)bajt|=0x80;
	}while(--i);
	return bajt;
}
uint8_t onewire_reset(void)
{
	uint8_t err;
	uint8_t sreg;
	ONEWIRE_OUT_LOW; // wy³¹czenie wewnêtrznego podci¹gania
	ONEWIRE_DDR_OUT; // ustawienie na 1wire zera
	_delay_us(480);		//odczekanie 480us
	sreg=SREG;
	cli();
	ONEWIRE_DDR_IN; // ustawienie 1wire jako wejœcie
	_delay_us(66);	//odczekanie 66us
	err=ONEWIRE_GET_IN;		//je¿eli linia jest ustawiona na 1 to nie ma pod³¹czonych uk³adów
	//je¿eli linia 1wire wyzerowana to wykryto uk³ad
	SREG=sreg;
	// po opóŸnieniu uk³ad powinien zwolniæ liniê
	// która jest podci¹gniêta do 1 przez rezystor je¿eli nadal 0 to b³¹d linii
	_delay_us(480-66);
	if(ONEWIRE_GET_IN==0)err=1;
	return err;
}
uint8_t onewire_read_byte(void)
{
	return onewire_write_byte(0xFF);
}

uint8_t onewire_rom_search(uint8_t diff,uint8_t *id)
{
	uint8_t i, j, next_diff;
	uint8_t b;

	if(onewire_reset())return ONEWIRE_PRESENCE_ERR;	// nie wykryto urz¹dzeñ na magistrali 1wire

	onewire_write_byte(ONEWIRE_SEARCH_ROM);			// wys³anie komendy SEARCH ROM
	next_diff=ONEWIRE_LAST_DEVICE;			// bez zmian ostatniego urz¹dzenia

	i=ONEWIRE_ROMCODE_SIZE*8;					// 8 bajtów
	do
	{
		j = 8;
		do
		{
			b=onewire_ctrl(1);			// odczyt jednego bitu
			if(onewire_ctrl(1))			// odczyt drugiego bitu
			{
				if(b)return ONEWIRE_DATA_ERR;				// je¿eli 11 -> b³¹d
			}
			else
			{
				if(!b)
				{				// je¿eli 00 -> dwa urz¹dzenia
					if(diff>i||((*id&1)&&diff!=i))
					{
						b=1;
						next_diff=i;
					}
				}
			}
			onewire_ctrl(b);	// zapisz bit
			*id>>=1;
			if(b)*id|=0x80;			// przechowaj bit
			i--;
		}while(--j);
		id++;					// nastêpny bajt
	}while(i);
	return next_diff;
}


void onewire_com(uint8_t command,uint8_t *id)
{
	uint8_t i;
	onewire_reset();
	if(id)
	{
		onewire_write_byte(ONEWIRE_MATCH_ROM);
		i=ONEWIRE_ROMCODE_SIZE;
		do
		{
			onewire_write_byte(*id);
			id++;
		}while(--i);
	}
	else
	{
		onewire_write_byte(ONEWIRE_SKIP_ROM);
	}
	onewire_write_byte(command);
}
