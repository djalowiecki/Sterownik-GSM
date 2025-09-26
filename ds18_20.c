/*
 * ds18_20.c
 *
 *  Created on: 2015-01-08
 *       Autor: Dawid Ja³owiecki
 */
#include <avr/io.h>
#include "onewire.h"
#include "ds18_20.h"

uint8_t	crc8(uint8_t *dane_we,uint16_t liczba_bitow)
{
	uint8_t	 crc;
	uint16_t petla_zlicz;
	uint8_t  licz_bitow;
	uint8_t  dane;
	uint8_t  zwrotny_bit;
	crc = CRC8INIT;
	for (petla_zlicz=0;petla_zlicz!=liczba_bitow;petla_zlicz++)
	{
		dane=dane_we[petla_zlicz];
		licz_bitow=8;
		do
		{
			zwrotny_bit=(crc^dane)&0x01;
			if(zwrotny_bit==0x01)
			{
				crc=crc^CRC8POLY;
			}
			crc=(crc>>1)&0x7F;
			if(zwrotny_bit==0x01)
			{
				crc=crc|0x80;
			}
			dane=dane>>1;
			licz_bitow--;
		}while(licz_bitow>0);
	}
	return crc;
}
uint8_t pomiar_na_cel(uint8_t kod_rodziny,uint8_t *sp,uint8_t* subzero,uint8_t* cel,uint8_t* cel_frac_bits)
{
	uint16_t pomiar;
	uint8_t t_tab1[16] = {0,1,1,2,2,3,4,4,5,6,6,7,7,8,9,9};
	pomiar = sp[0];  // LSB
	pomiar |= ((uint16_t)sp[1])<<8; // MSB
	//meas = 0xff5e; meas = 0xfe6f;
	//  only work on 12bit-base
	if(kod_rodziny== DS18S20_ID )
	{ // 9 -> 12 bit if 18S20
		 //Extended measurements for DS18S20 contributed by Carsten Foss
		 pomiar&=(uint16_t)0xfffe;	// Discard LSB , needed for later extended precicion calc
		 pomiar<<=3;					// Convert to 12-bit , now degrees are in 1/16 degrees units
		 pomiar+=(16-sp[6])-4;	// Add the compensation , and remember to subtract 0.25 degree (4/16)
	}
	// check for negative
	if (pomiar&0x8000)
	{
		*subzero=1;      // mark negative
		pomiar^= 0xffff;  // convert to positive => (twos complement)++
		pomiar++;
	}
	else *subzero=0;
	/*// clear undefined bits for B != 12bit
	if ( fc == DS18B20_ID ) { // check resolution 18B20
	i = sp[DS18B20_CONF_REG];
	if ( (i & DS18B20_12_BIT) == DS18B20_12_BIT ) ;
	else if ( (i & DS18B20_11_BIT) == DS18B20_11_BIT )
	meas &= ~(DS18B20_11_BIT_UNDF);
	else if ( (i & DS18B20_10_BIT) == DS18B20_10_BIT )
	else { // if ( (i & DS18B20_9_BIT) == DS18B20_9_BIT ) {
	meas &= ~(DS18B20_9_BIT_UNDF);
	}
	}*/
	*cel=(uint8_t)(pomiar>>4);
	*cel_frac_bits=t_tab1[(uint8_t)(pomiar&0x000F)];
	return DS18_20_OK;
	}



	/* compare temperature values (full celsius only)
	   returns -1 if param-pair1 < param-pair2
	            0 if ==
				1 if >    */
	/*int DS18X20_temp_cmp(uint8_t subzero1, uint16_t cel1,
		uint8_t subzero2, uint16_t cel2)
	{
		int16_t t1 = (subzero1) ? (cel1*(-1)) : (cel1);
		int16_t t2 = (subzero2) ? (cel2*(-1)) : (cel2);

		if (t1<t2) return -1;
		if (t1>t2) return 1;
		return 0;
	}*/

	/* find DS18X20 Sensors on 1-Wire-Bus
	   input/ouput: diff is the result of the last rom-search
	   output: id is the rom-code of the sensor found */
void szukanie_czuj(uint8_t *diff, uint8_t id[])
{
	for(;;)
	{
		*diff=onewire_rom_search(*diff,&id[0]);
		if(*diff==ONEWIRE_PRESENCE_ERR||*diff==ONEWIRE_DATA_ERR||*diff==ONEWIRE_LAST_DEVICE)return;
		if(id[0]==DS18B20_ID||id[0]==DS18S20_ID)return;
	}
}
uint8_t szukanie_1wire(void)
{
	uint8_t i;
	uint8_t id[ONEWIRE_ROMCODE_SIZE];
	uint8_t diff, il_czuj;
	il_czuj=0;
	for(diff=ONEWIRE_SEARCH_FIRST;diff!=ONEWIRE_LAST_DEVICE&&il_czuj<MAX_SEN;)
	{
		szukanie_czuj(&diff,&id[0]);
		if(diff == ONEWIRE_PRESENCE_ERR )
		{
			break;
		}
		if( diff == ONEWIRE_DATA_ERR )
		{
			break;
		}
		for (i=0;i<ONEWIRE_ROMCODE_SIZE;i++) SensorID[il_czuj][i]=id[i];
		il_czuj++;
	}
	return il_czuj;
}




	/* get power status of DS18x20
	   input  : id = rom_code
	   returns: DS18X20_POWER_EXTERN or DS18X20_POWER_PARASITE */
	/*uint8_t	DS18X20_get_power_status(uint8_t id[])
	{
		uint8_t pstat;
	    onewire_reset();
	    onewire_com(DS18X20_READ_POWER_SUPPLY, id);
	    pstat=ow_bit_io(1); // pstat 0=is parasite/ !=0 ext. powered
	    ow_reset();
		return (pstat) ? DS18X20_POWER_EXTERN:DS18X20_POWER_PARASITE;
	}*/

	/* start measurement (CONVERT_T) for all sensors if input id==NULL
	   or for single sensor. then id is the rom-code */
uint8_t rozpoczecie_pomiaru(uint8_t id[])
{
	onewire_reset(); //**
	if( onewire_input_pin_state() )
	{ // only send if bus is "idle" = high
		onewire_com(CONV_T,id);
		return DS18_20_OK;
	}
	else
	{
		return DS18_20_START_FAIL;
	}
}

	/* reads temperature (scratchpad) of sensor with rom-code id
	   output: subzero==1 if temp.<0, cel: full celsius, mcel: frac
	   in millicelsius*0.1
	   i.e.: subzero=1, cel=18, millicel=5000 = -18,5000°C */
uint8_t pomiar_temp(uint8_t id, uint8_t *znak, uint8_t *stopnie, uint8_t *stopnie_przecinek)
{
	uint8_t i;
	uint8_t sp[DS18_20_SP_SIZE];
	onewire_reset(); //**
	onewire_com(RD_SCR, id);
	for(i=0;i<DS18_20_SP_SIZE;i++)sp[i]=onewire_read_byte();
	if(crc8(&sp[0],DS18_20_SP_SIZE))return DS18_20_ERR_CRC;
	pomiar_na_cel(id,sp,znak,stopnie,stopnie_przecinek);
	return DS18_20_OK;
}
	/* reads temperature (scratchpad) of a single sensor (uses skip-rom)
	   output: subzero==1 if temp.<0, cel: full celsius, mcel: frac
	   in millicelsius*0.1
	   i.e.: subzero=1, cel=18, millicel=5000 = -18,5000°C */
uint8_t poj_pomiar_temp(uint8_t familycode, uint8_t *subzero, uint8_t *cel, uint8_t *cel_frac_bits)
{
	uint8_t i;
	uint8_t sp[DS18_20_SP_SIZE];
	onewire_com(RD_SCR,0);
	for(i=0;i<DS18_20_SP_SIZE;i++)sp[i]=onewire_read_byte();
	if(crc8(&sp[0],DS18_20_SP_SIZE))return DS18_20_ERR_CRC;
	pomiar_na_cel(familycode,sp,subzero,cel,cel_frac_bits);
	return DS18_20_OK;
}


