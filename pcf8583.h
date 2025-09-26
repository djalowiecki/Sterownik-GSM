/*
 * pcf8583.h
 *
 *  Created on: 2014-12-31
 *       Autor: Dawid Ja³owiecki
 */

#ifndef PCF8583_H_
#define PCF8583_H_

#define PCF_ADDR 0xA2 //pin A0 uk³adu PCF8583 pod³¹czony do "1"

#define ADD_PCF8583	0xA2

#define SLA_W_PCF ADD_PCF8583
#define SLA_R_PCF ADD_PCF8583+1

#endif /* PCF8583_H_ */


void pcf_read();	// pomocnicza funkcja odczytu danych z zegara RTC
void pcf_write(uint8_t sec, uint8_t min,uint8_t godz);	//zapis wartoœci do uk³adu RTC
