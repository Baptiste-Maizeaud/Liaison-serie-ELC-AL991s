#include "header.h"
int main(void) {
  USART_Init(MYUBRR);
  USART1_Init(MYUBRR);

  sei();  // Autorise les interruptions

  //test de USART_Transmit(*str);
  //USART_putsln("IUT DE Troyes ");
  //USART_putsln("IUT DE Troyes ");
  while (1) {
    //if (flag_rx) {
    //  flag_rx = 0;
    //  USART_Transmit(data_recue + 1);
    //}
  //powerSet();
  menuAlim();
    // avec le getBuffer
   /* if (rx_counter0 != 0) {
      USART_Transmit(getBuffer() + 1);
      _delay_ms(10);  // Délai de 10 ms pour ralentir la lecture du buffer
    }*/
  }
}