

#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdbool.h> // Indispensable pour le type 'bool' en C

#define RX_BUFFER_SIZE0 8
#define FOSC 16000000 // Clock Speed
#define BAUD 9600
#define MYUBRR FOSC/16/BAUD-1

#define FRAMING_ERROR (1<<FE0)
#define PARITY_ERROR  (1<<UPE0)
#define DATA_OVERRUN  (1<<DOR0)

volatile char voie;
volatile char signe;
volatile char tension;
volatile   char sortie[4]= {'a', '+', '0', '0'};;



// Variables du buffer circulaire pour USART0 (volatile car modifiées dans l'ISR)
volatile char rx_buffer0[RX_BUFFER_SIZE0];
volatile unsigned char rx_wr_index0 = 0;
volatile unsigned char rx_rd_index0 = 0;
volatile unsigned char rx_counter0 = 0;
volatile bool rx_buffer_overflow0 = false;
