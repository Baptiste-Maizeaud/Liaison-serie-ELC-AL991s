//Ajouts de la fonction USART_puts (pour transmettre une chaine de charactère)
void USART_puts(unsigned char *str) {
  do {
    USART0_Transmit(*str);
  } while (*++str != 0);  // Avance l'ADRESSE de +1 (0x400 -> 0x401)
}

