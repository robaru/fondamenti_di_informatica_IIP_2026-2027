/*
  Una funzione ricorsiva chiama se stessa su un problema più piccolo.
  Servono sempre due parti:
  - il caso base, in cui la funzione risponde subito senza richiamarsi;
  - il passo ricorsivo, che si avvicina al caso base.
*/

#include <stdio.h>

int somma(int *v, int n);

int main()
{
  int v[4] = {3, 7, 2, 5};

  int totale = somma(v, 4);
  printf("La somma è %d\n", totale);

  return 0;
}

// La somma di n elementi è l'ultimo elemento + la somma dei primi n - 1
int somma(int *v, int n)
{
  // Caso base: nessun elemento, la somma è 0
  if (n == 0)
  {
    printf("somma(v, 0) restituisce 0\n");
    return 0;
  }

  // Passo ricorsivo: l'array da sommare ha un elemento in meno
  int risultato = v[n - 1] + somma(v, n - 1);

  // Le chiamate si chiudono in ordine inverso: l'ultima aperta è la prima a finire
  printf("somma(v, %d) restituisce %d\n", n, risultato);
  return risultato;
}
