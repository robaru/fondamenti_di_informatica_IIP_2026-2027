/*
  Ricerca binaria ricorsiva: a ogni chiamata l'intervallo si dimezza.
  Inizio e fine sono parametri, così la funzione può lavorare su un pezzo dell'array.
*/

#include <stdio.h>

int ricerca_binaria(int *v, int inizio, int fine, int x);

int main()
{
  // Stesso esempio della ricerca binaria: cerchiamo 23
  int v[10] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};
  int pos = ricerca_binaria(v, 0, 9, 23);
  printf("23 è in posizione %d\n", pos);

  return 0;
}

int ricerca_binaria(int *v, int inizio, int fine, int x)
{
  printf("cerco %d tra le posizioni %d e %d\n", x, inizio, fine);

  // Caso base: intervallo vuoto, x non c'è
  if (inizio > fine)
  {
    return -1;
  }

  int centro = (inizio + fine) / 2;

  // Caso base: trovato
  if (v[centro] == x)
  {
    return centro;
  }

  // Passo ricorsivo: cerchiamo nella metà giusta
  if (x < v[centro])
  {
    return ricerca_binaria(v, inizio, centro - 1, x);
  }
  return ricerca_binaria(v, centro + 1, fine, x);
}
