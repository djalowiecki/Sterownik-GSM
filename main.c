/*
 * main.c
 *
 *  Created on: 2014-12-27
 *       Autor: Dawid Ja³owiecki
 */

#include <avr/io.h>
#include <util/delay.h>
#include <avr/pgmspace.h>
#include <avr/interrupt.h>
#include "twi.h"
#include "pcf8583.h"
#include "lcd44780.h"
#include "onewire.h"
#include <inttypes.h>
#include "ds18_20.h"
#include "sht.h"
#include "uart.h"

#define LED_PIN (1<<PA2)
#define LED_TOG PORTA^=LED_PIN

#define LED_PIN1 (1<<PA3)
#define LED_TOG1 PORTA^=LED_PIN1

unsigned int int2bcd(unsigned int bcd);
void display_hours(void);
void display_data(unsigned char dane[], unsigned int adr, unsigned int rozmiar);
void gsm_controller_init(void);

unsigned char gsm_controller_str []={"Sterownik GSM"};
unsigned char no_sensors_error_str []={"brak czujnikow"};
unsigned char onewire_initialized_str []={"1wire->ok"};
unsigned char temperature1_lb_str []={"T1="};
unsigned char temperature2_lb_str []={"T2="};
unsigned char temperature3_lb_str []={"T3="};

//volatile uint8_t clk=0;
volatile unsigned int hz=0;

volatile char uart_rx_buf[UART_RX_BUF_SIZE];

unsigned int rtc_data_buf[3];	//bufor odczytu danych z RTC

unsigned int ds1820_count;	//iloœæ wykrytych czujników DS1820
uint8_t ds1820_sign_t1, ds1820_temp_high_byte_t1, ds1820_temp_low_byte_t1;
uint8_t ds1820_sign_t2, ds1820_temp_high_byte_t2, ds1820_temp_low_byte_t2;
uint8_t ds1820_sign_t3, ds1820_temp_high_byte_t3, ds1820_temp_low_byte_t3;

unsigned int rhlinear;
unsigned int tempc;
unsigned int znak_sht;

unsigned int lcd;

unsigned int int2bcd(unsigned int bcd);
void sht_pom(unsigned int com);
void lcd_temp(unsigned int a,unsigned int z);
void lcd_hum(unsigned int rh,unsigned int z_rh);
void sms_send();

int main(void)
{
	unsigned int temp_bcd0=0;
	unsigned int temp_bcd1=0;
	unsigned int znak_pom=0;
	unsigned int znacznik_sms=0;

	DDRD=0xBF;

	DDRB=0xFF;

	gsm_controller_init();

	ds1820_count=szukanie_1wire(); //szukanie czuników na linii 1wire

	if(ds1820_count==0)
	{
		display_data(no_sensors_error_str,LCD_LINE_1,sizeof(no_sensors_error_str)-1); //wyœwietlenie na wyœwietlaczu braku czujników temperatury
	}
	else
	{
		lcd_write_com(LCD_CLR);
		display_data(onewire_initialized_str,LCD_LINE_1,sizeof(onewire_initialized_str)-1); //wykrycie czujników
	}
	_delay_ms(1000);
	lcd_write_com(LCD_CLR);

	_delay_us(750);
	unsigned int licznik=0;

	usart0_init(UBRR);
	LED_TOG;



	while(1)
	{

		if(hz)
		{
			if(licznik==1)rozpoczecie_pomiaru(0);//rozpoczêcie pomiaru we wszystkich wykrytych czujnikach
			pcf_read();	//odczyt aktualnego czasu z RTC
			display_hours();	//wyœwietlanie czasu na lcd
			hz=0;			//zerowanie znacznika przerwania


			if(licznik==2)
			{
				if(DS18_20_OK==pomiar_temp(SensorID[0][0],&ds1820_sign_t1,&ds1820_temp_high_byte_t1,&ds1820_temp_low_byte_t1))
				{
					znak_pom=ds1820_sign_t1;
					temp_bcd0=int2bcd(ds1820_temp_high_byte_t1);
					temp_bcd1=int2bcd(ds1820_temp_low_byte_t1);
					display_data(temperature1_lb_str,LCD_LINE_1,sizeof(temperature1_lb_str)-1);
					LED_TOG;
				}
			}

			if(licznik==3)
			{
				if(DS18_20_OK==pomiar_temp(SensorID[1][0],&ds1820_sign_t2,&ds1820_temp_high_byte_t2,&ds1820_temp_low_byte_t2))
				{
					znak_pom=ds1820_sign_t2;
					temp_bcd0=int2bcd(ds1820_temp_high_byte_t2);
					temp_bcd1=int2bcd(ds1820_temp_low_byte_t2);
					display_data(temperature2_lb_str,LCD_LINE_1,sizeof(temperature2_lb_str)-1);
					LED_TOG;
				}

			}

			if(licznik==4)
			{
				if(DS18_20_OK==pomiar_temp(SensorID[2][0],&ds1820_sign_t3,&ds1820_temp_high_byte_t3,&ds1820_temp_low_byte_t3))
				{
					znak_pom=ds1820_sign_t3;
					temp_bcd0=int2bcd(ds1820_temp_high_byte_t3);
					temp_bcd1=int2bcd(ds1820_temp_low_byte_t3);
					display_data(temperature3_lb_str,LCD_LINE_1,sizeof(temperature3_lb_str)-1);
					LED_TOG;
				}

			}
			if(licznik==5)
			{
				sht_pom(SHT_RHUM);
				LED_TOG;
			}
			if(licznik==6)
			{
				sht_pom(SHT_TEMP);
				LED_TOG;
				licznik=0;
			}
			if(rtc_data_buf[2]==7)znacznik_sms=1;
			if((rtc_data_buf[2]==8)&&(znacznik_sms==1))
			{
				sms_send();
				znacznik_sms=0;
			}
			licznik++;
			lcd_temp(temp_bcd0,znak_pom);
			lcd_hum(rhlinear,znak_sht);
			//lcd_write_data(lcd);

		}
	}
}
unsigned int int2bcd(unsigned int bcd) //funkcja zamiany liczby ca³kowitej na liczbê w kodzie BCD
{
	unsigned int pom,pom1,pom2;
	pom=bcd;
	pom1=pom%10;
	pom2=pom/10;
	pom1=(pom2<<4)|pom1;
	return pom1;
}
void display_hours(void)  //funkcja wyœwietlaj¹ca godzinê na lcd
{
	lcd_write_com(LCD_DDR_ADD|LCD_LINE_2|8);
	unsigned int i,j;
	unsigned int k,l;
	i=3;
	for(j=0;j<sizeof(rtc_data_buf);j++)
	{
		k=(rtc_data_buf[i-1]>>4)|0x30;
		lcd_write_data(k);
		l=(0x0F&rtc_data_buf[i-1])|0x30;
		lcd_write_data(l);
		i--;
		if(i>0)lcd_write_data(0x3A);
		else i=3;
	}
}

void display_data(unsigned char dane[], unsigned int adr,unsigned int rozmiar)
{
	lcd_write_com(LCD_DDR_ADD|adr);
	unsigned int k,l;
	l=rozmiar;
	for(k=0;k<l;k++)
	{
		lcd_write_data(dane[k]);
	}
}

ISR(INT4_vect)				//przerwanie co sekundê od zegara RTC PCF8583
{
	hz=1;
}
void gsm_controller_init(void)
{
	unsigned int sekunda=50;
	unsigned int minuta=59;
	unsigned int godzina=7;	//dane pocz¹tkowe: godziny, minuty, sekundy
	unsigned int sek_bcd;
	unsigned int min_bcd;
	unsigned int godz_bcd;	//przetworzone dane na kod BCD
	DDRA|=LED_PIN;
	DDRA|=LED_PIN1;

	DDRB=0xFF;
	DDRF=0xFF;
	DDRC=0xFF;

	EICRB |= (1<<ISC40);	// wyzwalanie zboczem opadaj¹cym
	EIMSK |= (1<<INT4);		// odblokowanie przerwania
	PORTE |= (1<<PE4);		// podci¹gniêcie pinu INT0 do VCC

	godz_bcd=int2bcd(godzina);  //zamiana godziny na kod BCD
	min_bcd=int2bcd(minuta);	//zamiana minut na kod BCD
	sek_bcd=int2bcd(sekunda);	//zamiana sekund na kod BCD

	pcf_write(sek_bcd,min_bcd,godz_bcd); //wpisanie wartoœci pocz¹tkowej

	lcd_init();				//inicjalizacja wyœwietlacza lcd ze sterownikiem HD44780
	lcd_write_com(LCD_CLR);	//zerowanie wyœwietlacza

	pcf_read();	//odczyt aktualnego czasu z RTC
	display_hours();	//wyœwietlanie czasu na lcd

	sei();

	display_data(gsm_controller_str,LCD_LINE_1,sizeof(gsm_controller_str)-1);	//wyœwietlanie ekranu powitalnego
	_delay_ms(1000);

	SHT_SCK_OUT;
	SHT_DATA_IN;
}
void sht_pom(unsigned int com)
{
	sht_start();
	if(com==SHT_RHUM)
	{
	rhlinear=sht_rhum();
	rhlinear=humidity(rhlinear);
	rhlinear=int2bcd((unsigned int)rhlinear);
	}
	if(com==SHT_TEMP)
	{
		sht_start();
		tempc=sht_temp();
		tempc=temperature(tempc);
		if((tempc&0xFF00)>0)
		{
			tempc=~tempc;
			tempc=tempc+1;
			znak_sht=1;
		}
		tempc=int2bcd((unsigned int)tempc);
	}
}
void lcd_temp(unsigned int a,unsigned int z)
{
	lcd_write_com(LCD_DDR_ADD|LCD_LINE_1|3);
	if(z==0x01)lcd_write_data(0x2D); //je¿eli wystêpuje znak -
	else lcd_write_data(0x20); //je¿eli brak znaku - to wstaw puste pole
	lcd_write_com(LCD_DDR_ADD|LCD_LINE_1|4);
	if((a>>4)!=0)lcd_write_data(a>>4|0x30);
	else lcd_write_data(0x20);
	lcd_write_data(a|0x30);
	lcd_write_com(LCD_DDR_ADD|LCD_LINE_1|6);
	lcd_write_data(0xDF);
	lcd_write_data(0x43);
}
void lcd_hum(unsigned int rh,unsigned int z_rh)
{
	lcd_write_com(LCD_DDR_ADD|LCD_LINE_1|9);
	lcd_write_com(LCD_DDR_ADD|LCD_LINE_1|10);
	if((rh>>4)!=0)lcd_write_data(rh>>4|0x30);
	else lcd_write_data(0x20);
	lcd_write_data((rh&0x0F)|0x30);
	lcd_write_com(LCD_DDR_ADD|LCD_LINE_1|12);
	lcd_write_data(0x25);
	lcd_write_data(0x52);
	lcd_write_data(0x48);
}
void sms_send()
{
	cli();
	usart0_puts("AT+CMGS=");
	usart0_tx(0x22);
	usart0_puts("507462958");
	usart0_tx(0x22);
	usart0_tx(0x0D);
	usart0_tx(0x0D);
	usart0_tx(0x0A);
	while(usart0_rx()!=0x3E);
	usart0_puts("T1 = ");
	if(ds1820_sign_t1==1)usart0_tx('-');
	if(((int2bcd(ds1820_temp_high_byte_t1))>>4)!=0)usart0_tx((int2bcd(ds1820_temp_high_byte_t1))>>4|0x30);
	usart0_tx((int2bcd(ds1820_temp_high_byte_t1))|0x30);
	usart0_tx(',');
	usart0_tx((int2bcd(ds1820_temp_low_byte_t1))|0x30);
	usart0_tx(0x27);
	usart0_tx('C');
	usart0_tx(' ');
	usart0_puts("RH = ");
	if(ds1820_sign_t2==1)usart0_tx('-');
	usart0_tx(rhlinear>>4|0x30);
	usart0_tx((rhlinear&0x0F)|0x30);
	usart0_tx(0x25);
	usart0_tx(0x1A);
	usart0_tx(0x0D);
	sei();
}
