/*
  Tre modi di inserire un nodo: in coda, in testa e dopo un nodo dato.
  Dopo ogni inserimento si stampa la lista per vedere cosa è cambiato.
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
void print_list(struct Node *head);
void delete_list(struct Node *head);

struct Node *insert_tail(struct Node *head, char nome[]);
struct Node *insert_head(struct Node *head, char nome[]);
void insert_after(struct Node *prev, char nome[]);

int main()
{
  // Lista vuota: head vale NULL
  struct Node *head = NULL;

  // head va riassegnato perché con la lista vuota la testa cambia
  head = insert_tail(head, "Anna");
  head = insert_tail(head, "Marco");
  head = insert_tail(head, "Luca");
  print_list(head);

  printf("head prima: %p\n", head);
  struct Node *anna = head;

  head = insert_head(head, "Sara");

  printf("head dopo: %p\n", head);
  print_list(head);

  // Dopo Anna (la vecchia testa): head non cambia, quindi non serve riassegnarlo
  insert_after(anna, "Paolo");
  print_list(head);

  delete_list(head);

  return 0;
}

// Crea un nodo nella memoria dinamica; non è ancora collegato a nessun altro nodo
struct Node *new_node(char nome[])
{
  struct Node *node = (struct Node *)malloc(sizeof(struct Node));

  strcpy(node->nome, nome);
  node->next = NULL; // per ora è l'ultimo nodo

  return node;
}

// Scorre la lista dal primo nodo fino a NULL (la fine)
void print_list(struct Node *head)
{
  while (head != NULL)
  {
    printf("%s -> ", head->nome);
    head = head->next;
  }
  printf("NULL\n");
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

// Aggiunge il nodo dopo l'ultimo; ritorna la testa (che cambia solo se la lista era vuota)
struct Node *insert_tail(struct Node *head, char nome[])
{
  // lista vuota: il nuovo nodo è anche la testa
  if (head == NULL)
  {
    return new_node(nome);
  }

  // si cerca l'ultimo nodo: è quello con next uguale a NULL
  struct Node *last = head;
  while (last->next != NULL)
  {
    last = last->next;
  }
  last->next = new_node(nome);

  return head;
}

// valore ritornato è la nuova testa
struct Node *insert_head(struct Node *head, char nome[])
{
  struct Node *node = new_node(nome);

  node->next = head;

  return node;
}

// Inserisce il nuovo nodo subito dopo prev
void insert_after(struct Node *prev, char nome[])
{
  if (prev == NULL)
  {
    return;
  }

  struct Node *node = new_node(nome);
  node->next = prev->next; // prima il nuovo nodo punta al successivo...
  prev->next = node;       // ...poi prev punta al nuovo nodo (l'ordine conta!)
}
