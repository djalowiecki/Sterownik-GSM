/*
 * ds18_20.h
 *
 *  Created on: 2015-01-08
 *       Autor: Dawid Ja³owiecki
 */

#ifndef DS18_20_H_
#define DS18_20_H_


#define CONV_T 0x44		//CONVERT T - rozpoczêcie pojedynczej konwersji temperatury
#define WR_SCR 0x4E		//WRITE SCRATCHPAD - zapis 3 bajtów do uk³adu DS18_20 1->TH, 2->TL, 3->rejestr konfiguracyjny
#define RD_SCR 0xBE		//READ SCRATCHPAD - odczyt danych z TH,TL i rejestru konfiguracyjnego
#define CPY_SCR 0x48	//COPY SCRATCHPAD - kopiowanie danych z TH,TL i rejestru konfiguracyjnego do pamiêci EEPROM DS18_20
#define RCALL_EE 0xB8	//RECALL E2 - wywo³anie alarmów wartoœci TH,TL i rejestru konfiguracyjnego
#define RD_POW_SUPPLY 0xB4	//READ POWER SUPPLY - sprawdzenie czy uk³ad DS18_20 korzysta z zasilania "paraside"

#define DS18_20_OK          0x00 //
#define DS18_20_ERR       	0x01 //
#define DS18_20_START_FAIL  0x02 //
#define DS18_20_ERR_CRC   	0x03 //

#define MAX_SEN 3	// maksymalna iloœæ czujników pod³¹czonych do magistrali 1wire

#define DS18_20_SP_SIZE  9 //iloœæ bajtów pamiêci SCRATCHPAD czujników temperatury

#define DS18S20_ID 0x10		//definicja makra dla DS18S20
#define DS18B20_ID 0x28		//definicja makra dla DS18B20

#define CRC8INIT	0x00
#define CRC8POLY	0x18              //0X18 = X^8+X^5+X^4+X^0

uint8_t SensorID[MAX_SEN][ONEWIRE_ROMCODE_SIZE];

uint8_t	crc8 ( uint8_t *data_in, uint16_t number_of_bytes_to_read );

uint8_t szukanie_1wire(void);

uint8_t rozpoczecie_pomiaru(uint8_t id[]);

uint8_t pomiar_temp(uint8_t id, uint8_t *znak, uint8_t *stopnie, uint8_t *stopnie_przecinek);

uint8_t poj_pomiar_temp(uint8_t familycode, uint8_t *subzero, uint8_t *cel, uint8_t *cel_frac_bits);

#endif /* DS18_20_H_ */
