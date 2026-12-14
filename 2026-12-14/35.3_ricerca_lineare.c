/*
  Ricerca lineare: controlliamo gli elementi uno alla volta, dal primo all'ultimo.
  La funzione riceve l'array come puntatore, quindi dobbiamo passarle anche quanti elementi ha.
*/

#include <stdio.h>

void stampa_array(int *v, int n);
int ricerca_lineare(int *v, int n, int x);

int main()
{
  int voti[8] = {24, 18, 30, 27, 21, 30, 19, 25};

  // Nel main voti è un array: sizeof dà la dimensione di tutti gli 8 int
  printf("Nel main sizeof(voti) = %zu byte\n", sizeof(voti));
  stampa_array(voti, 8);

  int pos = ricerca_lineare(voti, 8, 27);
  printf("27 è in posizione %d\n", pos);

  pos = ricerca_lineare(voti, 8, 28);
  printf("28 è in posizione %d\n", pos);

  return 0;
}

// int v[] e int *v come parametro sono la stessa cosa: arriva l'indirizzo del primo elemento
void stampa_array(int *v, int n)
{
  // Qui v è solo un puntatore: sizeof non conosce più la lunghezza dell'array
  printf("Nella funzione sizeof(v) = %zu byte\n", sizeof(v));

  for (int i = 0; i < n; i++)
  {
    printf("%d ", v[i]);
  }
  printf("\n");
}

// Restituisce la posizione di x, oppure -1 se x non c'è
int ricerca_lineare(int *v, int n, int x)
{
  for (int i = 0; i < n; i++)
  {
    if (v[i] == x)
    {
      return i; // caso migliore: x è il primo elemento, 1 confronto
    }
  }

  return -1; // caso peggiore: x non c'è, n confronti
}
