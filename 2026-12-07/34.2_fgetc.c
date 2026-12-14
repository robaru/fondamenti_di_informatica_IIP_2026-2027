/*
  fgetc legge il file un carattere alla volta.
  Ogni carattere è un numero (il codice ASCII): anche l'a capo '\n', che vale 10.
*/

#include <stdio.h>

int main()
{
  FILE *fp = fopen("lista_spesa.txt", "r");

  if (fp == NULL)
  {
    printf("Errore: impossibile aprire il file\n");
    return 1;
  }

  int c; // int e non char: fgetc deve poter restituire anche EOF
  int righe = 0;

  while ((c = fgetc(fp)) != EOF)
  {
    if (c == '\n')
    {
      printf("'\\n' = %d\n", c);
      righe++;
    }
    else
    {
      printf("'%c' = %d\n", c, c);
    }
  }

  fclose(fp);

  printf("Righe: %d\n", righe);

  return 0;
}
