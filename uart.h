/*
 * uart.h
 *
 *  Created on: 2015-02-10
 *       Autor: Dawid Ja³owiecki
 */

#ifndef UART_H_
#define UART_H_

#define UART_BAUD 9600				//prêdkoœæ transmisji
#define UBRR F_CPU/16/UART_BAUD-1  //obliczanie wartoœci generatora dla trybu asynchronicznego normalnego

#define UART_RX_BUF_SIZE 32			// bufor odbioru 32 bajty
#define UART_RX_BUF_MASK ( UART_RX_BUF_SIZE - 1)

#define UART_TX_BUF_SIZE 16			// bufor nadawania 16 bajtów
#define UART_TX_BUF_MASK ( UART_TX_BUF_SIZE - 1)

void usart0_init( uint16_t uart_baud );

char uart_getc(void);
void uart_putc( char data );
void uart_puts(char *s);
//void uart_putint(int value, int radix);


#endif /* UART_H_ */
