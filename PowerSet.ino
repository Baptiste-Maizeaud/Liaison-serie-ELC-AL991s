#include <stdlib.h>





void powerSet(void) {

  
  for (int i = 0; i < 4; i++) {
    sortie[i] = getBuffer();
  }

  for (int i = 0; i < 4; i++) {
    USART0_Transmit((unsigned char)sortie[i]);
    USART1_Transmit((unsigned char)sortie[i]);
  }
  USART1_Transmit('\r');
  USART1_Transmit('\n');
  USART0_Transmit('\r');
  USART0_Transmit('\n');
}