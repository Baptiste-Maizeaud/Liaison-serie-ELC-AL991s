void USART0_Transmit(unsigned char data) {

  
  
  
  /* Wait for empty transmit buffer */

  while (!(UCSR0A & (1 << UDRE0)))
    ;
  /* Put data into buffer, sends the data */
  UDR0 = data;
}
void USART1_Transmit(unsigned char data) {

  
  
  
  /* Wait for empty transmit buffer */

  while (!(UCSR1A & (1 << UDRE1)))
    ;
  /* Put data into buffer, sends the data */
  UDR1 = data;
}



