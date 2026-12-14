/*
  Ricorsione su una lista: una lista è un nodo seguito da una lista più corta.
  Caso base: la lista vuota (NULL).
*/

#include <stdio.h>

struct Node
{
  int dato;
  struct Node *next;
};

int lunghezza(struct Node *head);

int main()
{
  // Lista 24 -> 18 -> 30 -> NULL, costruita senza malloc per tenere l'esempio corto
  struct Node terzo = {30, NULL};
  struct Node secondo = {18, &terzo};
  struct Node primo = {24, &secondo};

  int n = lunghezza(&primo);
  printf("La lista ha %d nodi\n", n);

  return 0;
}

int lunghezza(struct Node *head)
{
  // Caso base: lista vuota
  if (head == NULL)
  {
    printf("lunghezza(NULL) restituisce 0\n");
    return 0;
  }

  // Passo ricorsivo: questo nodo + la lunghezza del resto della lista
  int risultato = 1 + lunghezza(head->next);

  // Le chiamate si chiudono in ordine inverso: l'ultima aperta è la prima a finire
  printf("lunghezza(nodo %d) restituisce %d\n", head->dato, risultato);
  return risultato;
}
