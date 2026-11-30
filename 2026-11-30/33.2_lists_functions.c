/*
  Stessa lista di 33.1, ma le operazioni sono ora in funzioni: new_node crea un nodo,
  add_node_at_tail lo aggiunge in fondo, print_list stampa la lista e delete_list libera tutti i nodi.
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

struct Node *new_node(char nome[]);
void add_node_at_tail(struct Node *head, char nome[]);
void print_list(struct Node *head);
void delete_list(struct Node *head);
void delete_list_wrong(struct Node *head);

int main()
{
  struct Node *head = new_node("Anna");

  //struct Node *second = new_node("Marco");
  //head->next = second;
  head->next = new_node("Marco");

  add_node_at_tail(head, "Luca");

  print_list(head);

  // delete_list_wrong(head); // SBAGLIATA: usa head dopo free
  delete_list(head);

  return 0;
}

// Crea un nodo nella memoria dinamica; non è ancora collegato a nessun altro nodo
struct Node *new_node(char nome[])
{
  struct Node *node = (struct Node *)malloc(sizeof(struct Node));

  strcpy(node->nome, nome);
  node->next = NULL;

  return node;
}

// Aggiunge un nuovo nodo dopo l'ultimo (la lista non deve essere vuota)
void add_node_at_tail(struct Node *head, char nome[])
{
  // scorri la lista fino all'ultimo nodo
  struct Node *p = head;
  while (p->next != NULL)
  {
    p = p->next;
  }

  // collega il nuovo nodo dopo l'ultimo
  p->next = new_node(nome);
}

// Scorre la lista dal primo nodo fino a NULL (la fine)
void print_list(struct Node *head)
{
  struct Node *p = head;
  while (p != NULL)
  {
    printf("%s -> ", p->nome);
    p = p->next;
  }
  printf("NULL\n");
}

// SBAGLIATA: legge head->next dopo aver liberato head.
// Il risultato dipende dal sistema: può sembrare funzionare, non terminare o crashare.
void delete_list_wrong(struct Node *head)
{
  while (head != NULL)
  {
    free(head);
    head = head->next;
  }
}

// Libera i nodi uno alla volta
void delete_list(struct Node *head)
{
  while (head != NULL)
  {
    struct Node *current = head;
    head = head->next; // ci si sposta avanti PRIMA di fare free: dopo non si può più leggere next
    free(current);
  }
}
