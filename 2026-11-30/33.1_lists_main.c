/*
  Lista concatenata costruita a mano, tutta nel main: tre nodi creati con malloc e collegati
  con i puntatori next. Poi si scorre la lista per stamparla e si libera la memoria.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Un nodo contiene un nome (il dato) e l'indirizzo del nodo successivo
struct Node
{
  char nome[20];
  struct Node *next;
};

int main()
{
  // Ogni nodo è creato nella memoria dinamica
  struct Node *primo = (struct Node *)malloc(sizeof(struct Node));
  struct Node *secondo = (struct Node *)malloc(sizeof(struct Node));
  struct Node *terzo = (struct Node *)malloc(sizeof(struct Node));

  strcpy(primo->nome, "Anna");
  strcpy(secondo->nome, "Marco");
  strcpy(terzo->nome, "Luca");

  // Collegamento: primo -> secondo -> terzo -> NULL
  primo->next = secondo;
  secondo->next = terzo;
  terzo->next = NULL; // NULL segnala la fine della lista

  // La testa (head) è il primo nodo: da lì si raggiunge tutta la lista
  struct Node *head = primo;

  // Stampa: si parte dalla testa e si segue next finché non si arriva a NULL
  struct Node *current = head;
  while (current != NULL)
  {
    if(current->next == NULL)
      printf("(nome: %s, next: NULL) -- fine lista\n", current->nome);
    else
      printf("(nome: %s, next: %p) -> \n", current->nome, current->next);

    current = current->next;
  }

  printf("\n");

  // Ogni malloc ha il suo free
  free(primo);
  free(secondo);
  free(terzo);

  return 0;
}
