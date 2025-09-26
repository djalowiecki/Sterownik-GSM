/*
 * uart.c
 *
 *  Created on: 2015-02-10
 *       Autor: Dawid Ja³owiecki
 */



#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdlib.h>

#include "uart.h"


volatile char uart_rx_buf[UART_RX_BUF_SIZE];
volatile uint8_t uart_rx_pocz; //
volatile uint8_t uart_rx_kon; //

volatile char uart_tx_buf[UART_TX_BUF_SIZE];
volatile uint8_t uart_tx_pocz; //
volatile uint8_t uart_tx_kon; //


void usart0_tx(unsigned char dane)
{
	while(!(UCSR0A&(1<<UDRE0)));
	UDR0=dane;
}
unsigned char usart0_rx(void)
{
	while(!(UCSR0A&(1<<RXC0)));
	return UDR0;
}
void usart0_init(uint16_t uart_baud )
{
	UBRR0H=(uint8_t)(uart_baud>>8);
	UBRR0L=(uint8_t)uart_baud;
	UCSR0B|=(1<<RXEN0)|(1<<TXEN0);//|(1<<RXCIE0);
	UCSR0C|=(3<<UCSZ00);
}
void usart0_puts(char *s)		// wysy³a ³añcuch z pamiêci RAM na UART
{
  unsigned char c;
  while ((c = *s++)) usart0_tx(c);			// dopóki nie napotkasz 0 wysy³aj znak
}

char usart0_getc(void)
{
    if (uart_rx_pocz==uart_rx_kon)return 0;
    // obliczamy i zapamiêtujemy nowy indeks „ogona wê¿a” (mo¿e siê zrównaæ z g³ow¹)
    uart_rx_kon=(uart_rx_kon+1)&UART_RX_BUF_MASK;
    // zwracamy bajt pobrany z bufora  jako rezultat funkcji
    return uart_rx_buf[uart_rx_kon];
}

/*ISR(USART0_RX_vect)
{

	uint8_t indeks;
    char data;
    data=UDR0; //pobieramy natychmiast bajt danych z bufora sprzêtowego
    indeks=(uart_rx_pocz+1)&UART_RX_BUF_MASK;
	uart_rx_pocz=indeks; 		// zapamiêtujemy nowy indeks
	uart_rx_buf[indeks]=data; 	// wpisujemy odebrany bajt do bufora

}*/


