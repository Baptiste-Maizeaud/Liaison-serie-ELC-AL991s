# Pilotage série de l'alimentation ELC AL991s (ATmega2560 / C AVR)

Projet réalisé dans le cadre du module d'**Informatique Spécialisée (BUT GEII — parcours ESE)** à l'IUT de Troyes.  
L'objectif est de commander à distance une alimentation stabilisée programmable **ELC AL991s** via liaison série RS-232 depuis une carte **Arduino Mega 2560** programmée directement en **C bare-metal (registres AVR)**, sans bibliothèque Arduino `Serial`.

## Architecture matérielle

* **Microcontrôleur :** Arduino Mega 2560 (ATmega2560 @ 16 MHz)
* **USART0 (9600 bauds, 8N1) :** dialogue interactif avec le terminal PC (USB)
* **USART1 (9600 bauds, 8N1) :** envoi des trames de commande vers l'alimentation via un convertisseur **TTL / RS-232** et un câble **Null-Modem**
* **Instrument piloté :** alimentation stabilisée 3 voies **ELC AL991s** (Voies A, B et C)

## Structure du code

* `header.h` : définitions matérielles (`FOSC`, `BAUD`, `MYUBRR`), masques d'erreurs USART (`FE0`, `UPE0`, `DOR0`), tableau de trame `sortie[4]` et variables du buffer circulaire.
* `Usart_init.ino` : configuration bas niveau des registres `UBRRn`, `UCSRnB` et `UCSRnC` pour `USART0` et `USART1`.
* `ISR.ino` : routine d'interruption `ISR(USART0_RX_vect)` avec détection d'erreurs matérielles et remplissage d'un tampon circulaire de 8 octets.
* `getBuffer.ino` : lecture sécurisée du buffer circulaire avec protection atomique (`cli()` / `sei()`).
* `Usart_Transmit.ino` / `USART_puts.ino` / `USART_putsln.ino` : fonctions d'émission d'octets et de chaînes de caractères.
* `Menu.ino` : menu interactif permettant de sélectionner la voie (`a`, `b`, `c`), le signe (`+`, `-`) et la tension sur 2 caractères avec contrôle des plages de l'AL991s (bridage automatique de la voie `b` à `+05`).
* `PowerSet.ino` : lecture directe de 4 caractères et transmission de la trame formatée suivie de `<CR><LF>` (`\r\n`).
* `sketch_nov12a.ino` : boucle principale (`main`).

## Protocole de trame (ELC AL991s)

Les commandes envoyées sur `USART1` respectent le format suivant (terminé par `<CR>` / `0x0D`) :

```text
<voie><signe><tension_2_chiffres>\r
```

## Utilisation du menu interactif (`Menu.ino`)

> **Note :** Cette interface de menu n'a pas encore été testée en conditions réelles sur le matériel (alimentation ELC AL991s).

Au lancement sur le terminal série (`gtkterm` sur `USART0`), un menu interactif permet de modifier un à un les octets du tableau `sortie[4]` avant d'envoyer la commande complète à l'alimentation :

```text
1 - Channel (sortie[0])
2 - Signe   (sortie[1])
3 - Tension (sortie[2..3])
4 - Envoyer
Choix :
```
> **exemple d'utilisation du menu:** ci dessous vous trouverez un exemple du rendu de ce menu
```text
1 - Channel (sortie[0])
2 - Signe   (sortie[1])
3 - Tension (sortie[2..3])
4 - Envoyer
Choix : 1
Channel (a, b, c) : c
sortie : c+00

1 - Channel (sortie[0])
2 - Signe   (sortie[1])
3 - Tension (sortie[2..3])
4 - Envoyer
Choix : 2
Signe (+ ou -) : -
sortie : c-00

1 - Channel (sortie[0])
2 - Signe   (sortie[1])
3 - Tension (sortie[2..3])
4 - Envoyer
Choix : 3
Tension sur 2 chiffres (00..15) : 12
sortie : c-12

1 - Channel (sortie[0])
2 - Signe   (sortie[1])
3 - Tension (sortie[2..3])
4 - Envoyer
Choix : 4
Envoi : c-12
```
