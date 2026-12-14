/*
  Ricerca lineare contro ricerca binaria su un array grande: 10 milioni di elementi.
  Cerchiamo uno per uno tutti i numeri da 0 a 9999999 e contiamo quanti ci sono.
  - binaria: circa 24 passi per ogni ricerca, finisce in pochi secondi;
  - lineare: fino a 10 milioni di passi per ogni ricerca, richiede più di 10 ore;
    (si ferma con Ctrl+C).

  Per misurare il tempo usiamo clock() della libreria standard (time.h):
  restituisce quanto tempo di calcolo ha usato il programma finora.
  Lo leggiamo prima delle ricerche e poi durante: la differenza è il tempo passato.
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int ricerca_lineare(int *v, int n, int x);
int ricerca_binaria(int *v, int n, int x);

int main()
{
  int n = 10000000;

  // 10 milioni di int occupano 40 MB: troppi per un array locale, usiamo malloc
  int *v = malloc(n * sizeof(int));
  if (v == NULL)
  {
    printf("Memoria non disponibile\n");
    return 1;
  }

  // Array ordinato: 0, 2, 4, 6, ... (solo numeri pari)
  for (int i = 0; i < n; i++)
  {
    v[i] = 2 * i;
  }

  int scelta;
  printf("1 = ricerca lineare, 2 = ricerca binaria: ");
  scanf("%d", &scelta);

  // clock() conta il tempo di calcolo del programma; diviso CLOCKS_PER_SEC diventa in secondi
  clock_t partenza = clock();

  int trovati = 0;
  for (int x = 0; x < n; x++)
  {
    int pos;
    if (scelta == 1)
    {
      pos = ricerca_lineare(v, n, x);
    }
    else
    {
      pos = ricerca_binaria(v, n, x);
    }

    if (pos != -1)
    {
      trovati++;
    }

    // Ogni 100 ricerche riscriviamo la stessa riga con a che punto siamo:
    // \r torna a inizio riga, fflush stampa subito anche senza \n
    if (x % 100 == 0)
    {
      double secondi = (double)(clock() - partenza) / CLOCKS_PER_SEC;
      printf("\rCercati %d numeri su %d (%.1f s)", x, n, secondi);
      fflush(stdout);
    }
  }

  double secondi = (double)(clock() - partenza) / CLOCKS_PER_SEC;
  printf("\rCercati %d numeri su %d (%.1f s): ne ho trovati %d\n", n, n, secondi, trovati);

  free(v);
  return 0;
}

int ricerca_lineare(int *v, int n, int x)
{
  for (int i = 0; i < n; i++)
  {
    if (v[i] == x)
    {
      return i;
    }
  }

  return -1;
}

int ricerca_binaria(int *v, int n, int x)
{
  int inizio = 0;
  int fine = n - 1;

  while (inizio <= fine)
  {
    int centro = (inizio + fine) / 2;

    if (v[centro] == x)
    {
      return centro;
    }

    if (x < v[centro])
    {
      fine = centro - 1;
    }
    else
    {
      inizio = centro + 1;
    }
  }

  return -1;
}
