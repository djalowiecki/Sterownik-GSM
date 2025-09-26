/*
 * onewire.h
 *
 *  Created on: 2015-01-05
 *       Autor: Dawid Ja³owiecki
 */

#ifndef ONEWIRE_H_
#define ONEWIRE_H_

#define ONEWIRE_PIN  PG0
#define ONEWIRE_IN   PING
#define ONEWIRE_OUT  PORTG
#define ONEWIRE_DDR  DDRG

#define ONEWIRE_GET_IN 		(ONEWIRE_IN & (1<<ONEWIRE_PIN))
#define ONEWIRE_OUT_LOW 	ONEWIRE_OUT &= ~(1 << ONEWIRE_PIN)
#define ONEWIRE_OUT_HIGH 	ONEWIRE_OUT |= (1 << ONEWIRE_PIN)



#define ONEWIRE_DDR_IN ONEWIRE_DDR&=~(1<<ONEWIRE_PIN)
#define ONEWIRE_DDR_OUT ONEWIRE_DDR|=(1<<ONEWIRE_PIN)

#define ONEWIRE_MATCH_ROM	0x55
#define ONEWIRE_SKIP_ROM	    0xCC
#define	ONEWIRE_SEARCH_ROM	0xF0

#define	ONEWIRE_SEARCH_FIRST	0xFF		// start new search
#define	ONEWIRE_PRESENCE_ERR	0xFF
#define	ONEWIRE_DATA_ERR	    0xFE
#define ONEWIRE_LAST_DEVICE	0x00		// last device found

#define ONEWIRE_ROMCODE_SIZE 8

uint8_t onewire_input_pin_state();

uint8_t onewire_ctrl(uint8_t bit);

uint8_t onewire_write_byte (uint8_t bajt);

uint8_t onewire_read_byte (void);

uint8_t onewire_reset(void);

void onewire_com( uint8_t command, uint8_t *id );

uint8_t onewire_rom_search( uint8_t diff, uint8_t *id );

#endif /* ONEWIRE_H_ */
