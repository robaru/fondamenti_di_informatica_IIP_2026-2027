/*
  fgets legge il file una riga alla volta: la riga letta contiene anche il '\n' finale.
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

  char riga[100];
  int numero = 1;

  while (fgets(riga, 100, fp) != NULL)
  {
    printf("%d. %s", numero, riga); // niente '\n' nel printf: è già nella riga
    numero++;
  }

  fclose(fp);

  return 0;
}
