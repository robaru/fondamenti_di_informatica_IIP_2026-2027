/*
  Selection sort: ordina un array scambiando elementi.
  swap riceve gli indirizzi dei due elementi da scambiare.
  La funzione modifica l'array del main perché riceve il suo indirizzo.
*/

#include <stdio.h>

void stampa_array(int *v, int n);
void swap(int *a, int *b);
void selection_sort(int *v, int n);

int main()
{
  int a[5] = {64, 25, 12, 22, 11};
  printf("Selection sort\n");
  stampa_array(a, 5);
  selection_sort(a, 5);

  return 0;
}

void stampa_array(int *v, int n)
{
  for (int i = 0; i < n; i++)
  {
    printf("%d ", v[i]);
  }
  printf("\n");
}

void swap(int *a, int *b)
{
  int tmp = *a;
  *a = *b;
  *b = tmp;
}

// A ogni passo cerca il minimo nella parte non ordinata e lo mette in posizione i
void selection_sort(int *v, int n)
{
  for (int i = 0; i < n - 1; i++)
  {
    int pos_min = i;

    for (int j = i + 1; j < n; j++)
    {
      if (v[j] < v[pos_min])
      {
        pos_min = j;
      }
    }

    swap(&v[i], &v[pos_min]);

    printf("passo %d: ", i + 1);
    stampa_array(v, n);
  }
}
