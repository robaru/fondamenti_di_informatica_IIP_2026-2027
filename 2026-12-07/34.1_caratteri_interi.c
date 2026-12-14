/*
  Un char è un piccolo intero: il codice ASCII del carattere.
  Lo stesso valore si può stampare come carattere (%c) o come numero (%d).
*/

#include <stdio.h>

int main()
{
  char c = 'A';
  int n = c; // n vale 65, il codice ASCII di 'A'

  printf("'%c' ha codice %d\n", c, n);
  printf("Il carattere dopo '%c' è '%c'\n", c, c + 1);

  // In un file di testo i numeri sono scritti come caratteri:
  // il carattere '6' NON è il numero 6
  char cifra = '6';
  printf("'%c' ha codice %d, ma come numero vale %d\n", cifra, cifra, cifra - '0');

  // Le lettere minuscole hanno codici consecutivi
  for (char lettera = 'a'; lettera <= 'z'; lettera++)
  {
    printf("%c=%d ", lettera, lettera);
  }
  printf("\n");

  return 0;
}
