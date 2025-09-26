/*
 * sht.h
 *
 *  Created on: 2015-02-05
 *       Autor: Dawid Ja³owiecki
 */

#ifndef SHT_H_
#define SHT_H_

#define SHT_PORT PORTA
#define SHT_PIN  PINA
#define SHT_DDR  DDRA
#define SHT_DATA PA1
#define SHT_SCK  PA2

#define SHT_SCK_H	SHT_PORT|=(1<<SHT_SCK)
#define SHT_SCK_L	SHT_PORT&=~(1<<SHT_SCK)

#define SHT_DATA_H	SHT_PORT|=(1<<SHT_DATA)
#define SHT_DATA_L 	SHT_PORT&=~(1<<SHT_DATA)

#define SHT_DATA_IN SHT_DDR&=~(1<<SHT_DATA)
#define SHT_DATA_OUT SHT_DDR|=(1<<SHT_DATA)

#define SHT_SCK_OUT	SHT_DDR|=(1<<SHT_SCK)

#define SHT_DATA_GET (SHT_PIN&(1<<SHT_DATA))

#define SHT_TEMP 0x03
#define SHT_RHUM 0x05
#define SHT_RD_STAT_REG 0x07
#define SHT_WR_STAT_REG 0x06
#define SHT_SOFT_RES 0x1E

#define T 10

void sht_start();
uint16_t sht_rhum();
uint16_t sht_temp();
uint16_t humidity(uint16_t rhli);
uint16_t temperature(uint16_t tempi);


#endif /* SHT_H_ */
