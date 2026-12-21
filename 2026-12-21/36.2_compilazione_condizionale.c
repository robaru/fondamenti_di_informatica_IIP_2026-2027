/*
  Compilazione condizionale: alcune righe vengono compilate solo se una macro è definita o ha un certo valore.
  Provate a cancellare #define DEBUG o a cambiare LIVELLO_LOG e ricompilate.
*/
#include <stdio.h>

#define DEBUG
#define LIVELLO_LOG 1

int main()
{
  printf("Questo è il mio programma!\n");

#ifdef DEBUG
  printf("Questa riga serve solo per il debugging\n");
#endif

#if LIVELLO_LOG == 0
  printf("Messaggio MOLTO importante\n");
#elif LIVELLO_LOG == 1
  printf("Messaggio importante\n");
#else
  printf("Messaggio poco importante\n");
#endif

  return 0;
}
