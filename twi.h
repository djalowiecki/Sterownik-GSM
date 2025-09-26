/*
 * twi.h
 *
 *  Created on: 2014-12-30
 *       Autor: Dawid Ja³owiecki
 */

#ifndef TWI_H_
#define TWI_H_

/*-----------I2C--------------------------------------------------------------------------*/
#define TWI_BIT_RATE_REG 	TWBR	//rejestr przep³ywnoœci - dzielnik czêstotliwoœci generowanej na linii SCL w trybie master
//obliczanie czêstotliwoœci sygna³u SCL
//			CPU_clk_freq
//SCL_clk=-------------------
//			16+2*TWBR*4^TWPS
#define TWI_CTRL_REG 		TWCR	//rejestr zarz¹dzania TWI
#define TWINT	7				//TWI Interrupt Flag
#define TWEA	6				//TWI Enable Acknowledge Bit
#define TWSTA	5				//TWI Start Condition Bit
#define TWSTO	4				//TWI Stop Condition Bit
#define TWWC	3				//TWI Write Collision Flag
#define TWEN	2				//TWI Enable Bit
#define TWIE	0				//TWI Interrupt Enable
#define TWI_STAT_REG		TWSR	//rejestr statusu TWI
#define TWPS_1	1	//TWI Prescaler Bits - 	00-1
#define TWPS_0	0	//						01-4
					//						10-16
					//						11-64

#define TWI_DATA_REG		TWDR //Rejestr danych transmitowanych
#define TWI_SL_ADDR_REG		TWAR //Rejestr adresu TWI gdy dzia³a jako uk³ad podrzêdny



void TWI_start();
void TWI_stop();
void TWI_write(uint8_t bajt);
uint8_t TWI_read(uint8_t ack);
void TWI_write_buf(uint8_t ADD, uint8_t f_byte,uint8_t s_byte);
void TWI_read_buf();

#endif /* TWI_H_ */
