//avec une interruption
//changement de USART_RX_vect par USART0_RX_vect (arduino uno -> arduino Mega)
// Interruption déclenchée automatiquement à chaque réception d'un octet sur USART0
ISR(USART0_RX_vect) {
  char status = UCSR0A;          
  unsigned char data = UDR0;     // Récupération de l'octet reçu dans le registre de données

  // Vérification qu'aucune erreur matérielle (trame, parité, débordement) n'est survenue
  if ((status & (FRAMING_ERROR | PARITY_ERROR | DATA_OVERRUN)) == 0) {
    
    // Stocke l'octet dans le buffer  puis on incrémente l'indice d'écriture
    rx_buffer0[rx_wr_index0++] = data;
    
    // Si l'indice atteint la fin du tableau (8), on le remet au début (0)
    if (rx_wr_index0 == RX_BUFFER_SIZE0) rx_wr_index0 = 0;
    
    // Incrémente le compteur d'octets en attente et vérifie si le buffer est plein
    if (++rx_counter0 == RX_BUFFER_SIZE0) {
      rx_counter0 = 0;           // Réinitialise le compteur
      rx_buffer_overflow0 = 1;   // Signale un débordement (buffer plein / écrasement)
    }
  }
}