/*
  Ricerca binaria su un array ordinato: a ogni passo guardiamo l'elemento centrale
  e scartiamo metà dell'intervallo.
  Le due funzioni contano i passi in *passi: un parametro di uscita, perché
  il valore di ritorno è già occupato dalla posizione trovata.
*/

#include <stdio.h>

int ricerca_lineare(int *v, int n, int x, int *passi);
int ricerca_binaria(int *v, int n, int x, int *passi);

int main()
{
  // Array ordinato: 0, 2, 4, 6, ... (solo numeri pari)
  int v[1000];
  for (int i = 0; i < 1000; i++)
  {
    v[i] = 2 * i;
  }

  int passi;
  int pos = ricerca_binaria(v, 10, 14, &passi);
  printf("14 è in posizione %d (%d passi)\n\n", pos, passi);

  // Cerchiamo 1, che non c'è (è dispari): è il caso peggiore per entrambe
  int dimensioni[3] = {10, 100, 1000};

  printf("n       lineare  binaria\n");
  for (int k = 0; k < 3; k++)
  {
    int n = dimensioni[k];
    int passi_lineare;
    int passi_binaria;

    ricerca_lineare(v, n, 1, &passi_lineare);
    ricerca_binaria(v, n, 1, &passi_binaria);

    printf("%-7d %-8d %d\n", n, passi_lineare, passi_binaria);
  }

  return 0;
}

int ricerca_lineare(int *v, int n, int x, int *passi)
{
  *passi = 0;

  for (int i = 0; i < n; i++)
  {
    (*passi)++; // le parentesi servono: incrementiamo il valore puntato, non il puntatore
    if (v[i] == x)
    {
      return i;
    }
  }

  return -1;
}

int ricerca_binaria(int *v, int n, int x, int *passi)
{
  int inizio = 0;
  int fine = n - 1;
  *passi = 0;

  // Finché l'intervallo [inizio, fine] non è vuoto
  while (inizio <= fine)
  {
    (*passi)++;
    int centro = (inizio + fine) / 2;

    if (v[centro] == x)
    {
      return centro;
    }

    if (x < v[centro])
    {
      fine = centro - 1; // x può stare solo a sinistra
    }
    else
    {
      inizio = centro + 1; // x può stare solo a destra
    }
  }

  return -1;
}
