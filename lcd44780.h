/*
 * lcd44780.h
 *
 *  Created on: 2015-01-03
 *       Autor: Dawid Ja³owiecki
 */

#ifndef LCD44780_H_
#define LCD44780_H_

#define LCD_PORT	PORTC	//port do którego do³¹czony jest wyœwietlacz LCD2x16 z wbudowanym kontrolerem HD44780
#define RS		0			//sygna³ RS do³¹czony do pinu 0 - "0" -> instrukcje, "1"-> dane
#define ENABLE	1			//sygna³ ENABLE do³¹czony do pinu 1 , Sygna³ RW jest na sta³e do³¹czony do masy

#define LCD_DDR_ADD	0x80			//Ustawianie adresu komórki wyœwietlacza
#define LCD_LINE_1	0x00			//Linia 1
#define LCD_LINE_2	0x40			//Linia 2


#define LCD_FCN	0x20		//definicja trybu pracy wyœwietlacza LCD
#define D	4				//D -> 1 - interfejs 8-bitowy, 0 - interfejs 4-bitowy
#define N	3				//N -> 1 - wyœwietlacz 2-wierszowy, 0 - wyœwietlacz 1-wierszowy
#define F	2				//F -> 1 - rozmiar znaku 5x10, 0 - rozmiar znaku 5x7 punktów

#define LCD_CD_SHIFT 0x10	//Przesuwanie kursora/ okna wyœwietlania
#define S_C	3		//"1" przesuniêcie okna wyœwietlania
#define R_L	2		//"1" kierunek przesuniêcia kursora w prawo

#define LCD_DSP_ON_OFF	0x08	//w³¹czenie wyœwietlacza, kursora
#define D_ON_OFF 2		//"1" w³¹czenie wyœwietlacza
#define C		 1		//"1" w³aczenie kursora
#define B		 0		//"1" w³¹czenie migania kursora

#define LCD_ENT_MOD_SET	0x04	//przesuwanie wyœwietlacza lub kursora
#define I_D		1		//"1" - kursor lub okno przesuwa siê w prawo
#define S		0		//"1" - kursor stoi w miejscu, przesuwa siê okno

#define LCD_CR	0x02	//ustawienie kursora w pozycji pocz¹tkowej

#define LCD_CLR	0x01	//czyszczenie wyœwietlacza

void lcd_init();	//inicjalizacja wyœwietlacza LCD
void lcd_write_data(unsigned char dana);	//zapis danych do wyœwietlacza
void lcd_write_com(unsigned char com);	//zapis instrukcji do wyœwietlacza
void lcd_write(unsigned char bajt1);		//funkcja pomocnicza zapisywania ci¹gów danych do wyœwietlania


#endif /* LCD44780_H_ */
