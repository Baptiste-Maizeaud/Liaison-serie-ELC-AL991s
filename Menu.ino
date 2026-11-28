char lireCaractereMenu(void) {
  char c;
  do {
    c = getBuffer();
  } while (c == '\r' || c == '\n' || c == ' ');
  return c;
}

void afficherSortie(void) {
  USART_puts((unsigned char *)"sortie : ");
  for (int i = 0; i < 4; i++) {
    USART0_Transmit((unsigned char)sortie[i]);
  }
  USART_putsln((unsigned char *)"");
}

void reglerChannel(void) {
  while (1) {
    USART_puts((unsigned char *)"Channel (a, b, c) : ");
    char c = lireCaractereMenu();

    if (c >= 'A' && c <= 'Z') {
      c = (char)(c + ('a' - 'A'));
    }

    USART0_Transmit((unsigned char)c);
    USART_putsln((unsigned char *)"");

    if (c == 'a' || c == 'b' || c == 'c') {
      sortie[0] = c;

      if (sortie[0] == 'b') {
        sortie[1] = '+';
        if (sortie[2] > '0' || (sortie[2] == '0' && sortie[3] > '5')) {
          sortie[2] = '0';
          sortie[3] = '5';
        }
      }
      afficherSortie();
      break;
    }

    USART_putsln((unsigned char *)"Channel invalide (a, b ou c).");
  }
}

void reglerSigne(void) {
  if (sortie[0] == 'b') {
    sortie[1] = '+';
    afficherSortie();
    return;
  }

  while (1) {
    USART_puts((unsigned char *)"Signe (+ ou -) : ");
    char s = lireCaractereMenu();
    USART0_Transmit((unsigned char)s);
    USART_putsln((unsigned char *)"");

    if (s == '+' || s == '-') {
      sortie[1] = s;
      afficherSortie();
      break;
    }
  }
}

void reglerTension(void) {
  while (1) {
    if (sortie[0] == 'b') {
      USART_puts((unsigned char *)"Tension sur 2 chiffres (00..05) : ");
    } else {
      USART_puts((unsigned char *)"Tension sur 2 chiffres (00..15) : ");
    }

    char diz = lireCaractereMenu();
    USART0_Transmit((unsigned char)diz);

    char uni = lireCaractereMenu();
    USART0_Transmit((unsigned char)uni);
    USART_putsln((unsigned char *)"");

    if (diz >= '0' && diz <= '9' && uni >= '0' && uni <= '9') {
      int val = (diz - '0') * 10 + (uni - '0');
      int maxV = (sortie[0] == 'b') ? 5 : 15;

      if (val >= 0 && val <= maxV) {
        sortie[2] = diz;
        sortie[3] = uni;
        afficherSortie();
        break;
      }
    }

    USART_putsln((unsigned char *)"Tension invalide ou hors plage.");
  }
}

void envoyerSortie(void) {
  USART_puts((unsigned char *)"Envoi : ");
  for (int i = 0; i < 4; i++) {
    USART0_Transmit((unsigned char)sortie[i]);
    USART1_Transmit((unsigned char)sortie[i]);
  }
  USART1_Transmit('\r');
  USART1_Transmit('\n');
  USART_putsln((unsigned char *)"");
}

void menuAlim(void) {
  USART_putsln((unsigned char *)"");
  USART_putsln((unsigned char *)"1 - Channel (sortie[0])");
  USART_putsln((unsigned char *)"2 - Signe   (sortie[1])");
  USART_putsln((unsigned char *)"3 - Tension (sortie[2..3])");
  USART_putsln((unsigned char *)"4 - Envoyer");
  USART_puts((unsigned char *)"Choix : ");

  char choix = lireCaractereMenu();
  USART0_Transmit((unsigned char)choix);
  USART_putsln((unsigned char *)"");

  switch (choix) {
    case '1':
      reglerChannel();
      break;

    case '2':
      reglerSigne();
      break;

    case '3':
      reglerTension();
      break;

    case '4':
      envoyerSortie();
      break;

    default:
      USART_putsln((unsigned char *)"Choix invalide (1, 2, 3 ou 4).");
      break;
  }
}