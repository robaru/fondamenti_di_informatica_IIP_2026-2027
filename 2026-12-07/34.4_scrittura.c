/*
  Scrittura su file con fputc, fputs e fprintf: creiamo lo scontrino della spesa.
  Apri scontrino.txt con un editor di testo per vedere il risultato.
*/

#include <stdio.h>

int main()
{
  // "w" cancella il contenuto precedente: prova "a" ed esegui due volte
  FILE *fp = fopen("scontrino.txt", "w");

  if (fp == NULL)
  {
    printf("Errore: impossibile creare il file\n");
    return 1;
  }

  fputs("SCONTRINO\n", fp); // fputs non va a capo da sola: serve '\n'

  // fputc scrive un carattere alla volta
  for (int i = 0; i < 20; i++)
  {
    fputc('-', fp);
  }
  fputc('\n', fp);

  // fprintf funziona come printf, ma scrive nel file
  fprintf(fp, "pane   %d x %.2f\n", 2, 1.50);
  fprintf(fp, "latte  %d x %.2f\n", 1, 1.20);
  fprintf(fp, "Totale: %.2f euro\n", 2 * 1.50 + 1 * 1.20);

  fclose(fp);

  printf("Scontrino salvato in scontrino.txt\n");

  return 0;
}
