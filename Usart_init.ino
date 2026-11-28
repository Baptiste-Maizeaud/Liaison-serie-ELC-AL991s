void USART_Init(unsigned int ubrr)
{
/*Set baud rate */
UBRR0H = (unsigned char)(ubrr>>8);
UBRR0L = (unsigned char)ubrr;
/*Enable transmitter and receiver and interrupt */
UCSR0B = (1<<TXEN0)|(1<<RXEN0)|(1 << RXCIE0);

/* Set frame format: 8data, 1 bit de stop */
UCSR0C = (3<<UCSZ00);
}

void USART1_Init(unsigned int ubrr)
{
  UBRR1H = (unsigned char)(ubrr >> 8);
  UBRR1L = (unsigned char)ubrr;
  UCSR1B = (1 << TXEN1) | (1 << RXEN1);
  UCSR1C = (3 << UCSZ10);
}