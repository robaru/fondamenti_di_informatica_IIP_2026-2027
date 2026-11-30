/*
  Tre modi di rimuovere un nodo (testa, dopo un nodo dato, coda) e la ricerca di un nome.
  Ogni rimozione fa free del nodo tolto, dopo averlo scollegato dalla lista.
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

struct Node *remove_head(struct Node *head);
void remove_after(struct Node *prev);
struct Node *remove_tail(struct Node *head);
struct Node *find_node(struct Node *head, char nome[]);

int main()
{
  struct Node *head = NULL;
  head = insert_tail(head, "Anna");
  head = insert_tail(head, "Marco");
  head = insert_tail(head, "Luca");
  head = insert_tail(head, "Sara");
  head = insert_tail(head, "Paolo");
  print_list(head);

  // Rimozioni: head va riassegnato perché la testa può cambiare
  head = remove_head(head);
  print_list(head);

  remove_after(head); // toglie il nodo dopo la testa (Luca)
  print_list(head);

  head = remove_tail(head);
  print_list(head);

  // find_node ritorna il nodo trovato, oppure NULL se il nome non c'è
  struct Node *trovato = find_node(head, "Sara");
  if (trovato != NULL)
  {
    printf("Trovato: %s\n", trovato->nome);
  }

  trovato = find_node(head, "Giulia");
  if (trovato == NULL)
  {
    printf("Giulia non c'è\n");
  }

  delete_list(head);

  return 0;
}

// Crea un nodo nella memoria dinamica; non è ancora collegato a nessun altro nodo
struct Node *new_node(char nome[])
{
  struct Node *node = (struct Node *)malloc(sizeof(struct Node));

  strcpy(node->nome, nome);
  node->next = NULL; // questo nodo non è collegato a nessuna lista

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
  struct Node *current = NULL;
  while (head != NULL)
  {
    current = head;
    head = head->next; // ci si sposta avanti PRIMA di fare free: dopo non si può più leggere next
    free(current);
  }
}

// Aggiunge il nodo dopo l'ultimo (vedi 33.3)
struct Node *insert_tail(struct Node *head, char nome[])
{
  if (head == NULL) // lista vuota
  {
    return new_node(nome);
  }

  //trova ultimo nodo
  struct Node *last = head;

  while (last->next != NULL)
  {
    last = last->next;
  }

  last->next = new_node(nome);

  return head;
}

// Elimina il primo nodo e ritorna la nuova testa
struct Node *remove_head(struct Node *head)
{
  if (head == NULL)
  {
    return NULL;
  }

  struct Node *new_head = head->next;
  free(head);
  return new_head;
}

// Elimina il nodo che segue prev: prev "salta" il nodo e punta al successivo
void remove_after(struct Node *prev)
{
  if (prev == NULL || prev->next == NULL)
  {
    return;
  }

  struct Node *node_to_remove = prev->next;
  prev->next = node_to_remove->next;

  free(node_to_remove);
}

// Elimina l'ultimo nodo: serve il penultimo (prev) per poter usare remove_after
struct Node *remove_tail(struct Node *head)
{
  // lista vuota
  if (head == NULL)
  {
    return NULL;
  }

  // lista con un solo nodo: si elimina la testa
  if (head->next == NULL)
  {
    return remove_head(head);
  }

  // lista con 2 o più nodi: tail arriva all'ultimo, prev lo segue di un passo
  struct Node *tail = head;
  struct Node *prev = NULL;
  while (tail->next != NULL)
  {
    prev = tail;
    tail = tail->next;
  }

  remove_after(prev);

  return head;
}

// Ritorna il primo nodo con quel nome, oppure NULL se non lo trova
struct Node *find_node(struct Node *head, char nome[])
{
  while (head != NULL)
  {
    if (strcmp(head->nome, nome) == 0)
    {
      return head;
    }
    head = head->next;
  }

  return NULL;
}
