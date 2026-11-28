//equivalent du Serial.println
void USART_putsln(unsigned char *str)
{
USART_puts(str);
USART0_Transmit('\n'); //saut de ligne
USART0_Transmit('\r'); //retour au debut de ligne
}