/*
  Bubble sort: ordina un array scambiando elementi vicini.
  swap riceve gli indirizzi dei due elementi da scambiare.
  La funzione modifica l'array del main perché riceve il suo indirizzo.
*/

#include <stdio.h>
#include <stdbool.h>

void stampa_array(int *v, int n);
void swap(int *a, int *b);
void bubble_sort(int *v, int n);

int main()
{
  int a[5] = {64, 25, 12, 22, 11};
  printf("Bubble sort\n");
  stampa_array(a, 5);
  bubble_sort(a, 5);

  // Array già ordinato: bubble sort se ne accorge al primo passo e si ferma
  // int b[5] = {11, 12, 22, 25, 64};
  // printf("\nBubble sort su array già ordinato\n");
  // stampa_array(b, 5);
  // bubble_sort(b, 5);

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

// A ogni passo confronta gli elementi vicini: il più grande "sale" fino in fondo
void bubble_sort(int *v, int n)
{
  for (int i = 0; i < n - 1; i++)
  {
    bool scambiato = false;

    for (int j = 0; j < n - 1 - i; j++)
    {
      if (v[j] > v[j + 1])
      {
        swap(&v[j], &v[j + 1]);
        scambiato = true;
      }
    }

    printf("passo %d: ", i + 1);
    stampa_array(v, n);

    // Nessuno scambio in un intero passo: l'array è già ordinato
    if (!scambiato)
    {
      printf("nessuno scambio: ci fermiamo\n");
      return;
    }
  }
}
