#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Un nodo è un brano: titolo, autore, durata in secondi e indirizzo del brano successivo
struct Node
{
  char title[50];
  char artist[50];
  double duration;
  struct Node *next;
};

// funzioni già date dal testo
struct Node *new_node(const char title[], const char artist[], double duration);
struct Node *insert_tail(struct Node *head, const char title[], const char artist[], double duration);
struct Node *remove_head(struct Node *head);
void remove_after(struct Node *prev);
void print_list(struct Node *head);
void delete_list(struct Node *head);

// funzioni dell'esercizio
int shorten(struct Node *head);

int main()
{
  // la lista dell'esempio del testo
  struct Node *head = NULL;
  head = insert_tail(head, "Please Mr. Postman", "The Marvelettes", 148.0);
  head = insert_tail(head, "Comfortably Numb", "Pink Floyd", 382.0);
  head = insert_tail(head, "I Heard It Through the Grapevine", "Marvin Gaye", 300.0);
  head = insert_tail(head, "Please Mr. Postman", "The Beatles", 154.0); // stesso titolo, altro autore
  head = insert_tail(head, "Iron Man", "Black Sabbath", 356.0);
  print_list(head);

  // call a funzione
  int mod = shorten(head);

  printf("brani accorciati: %d (atteso 2)\n", mod);
  print_list(head);
  printf("lista vuota: %d (atteso 0)\n", shorten(NULL));

  delete_list(head);

  return 0;
}

int shorten(struct Node *head)
{
  if(head == NULL)
  {
    return 0;
  }

  struct Node *current = head;

  int count = 0;
  while(current != NULL)
  {
    if(current->duration > 300.0)
    {
      count++;
      current->duration = current->duration / 2.0;
    }

    current = current->next;
  }

  return count;
}






int shorten(struct Node *head)
{
  int accorciati = 0;
  struct Node *current = head;

  while (current != NULL)
  {
    if (current->duration > 300.0)
    {
      current->duration = current->duration / 2.0;
      accorciati++;
    }
    current = current->next;
  }

  return accorciati;
}

// ---------- funzioni già date (dalla lezione del 30/11, 33.3 e 33.4) ----------

// Crea un nodo nella memoria dinamica; non è ancora collegato a nessun altro nodo
struct Node *new_node(const char title[], const char artist[], double duration)
{
  struct Node *node = (struct Node *)malloc(sizeof(struct Node));

  strcpy(node->title, title);
  strcpy(node->artist, artist);
  node->duration = duration;
  node->next = NULL;

  return node;
}

// Aggiunge il nodo dopo l'ultimo
struct Node *insert_tail(struct Node *head, const char title[], const char artist[], double duration)
{
  if (head == NULL) // lista vuota
  {
    return new_node(title, artist, duration);
  }

  struct Node *last = head;
  while (last->next != NULL)
  {
    last = last->next;
  }

  last->next = new_node(title, artist, duration);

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

// Stampa la lista come nel testo, un brano per riga
void print_list(struct Node *head)
{
  while (head != NULL)
  {
    printf("[%s | %s | %.0fs]\n -> ", head->title, head->artist, head->duration);
    head = head->next;
  }
  printf("NULL\n\n");
}

// Libera i nodi uno alla volta
void delete_list(struct Node *head)
{
  struct Node *current = NULL;
  while (head != NULL)
  {
    current = head;
    head = head->next; // ci si sposta avanti PRIMA di fare free
    free(current);
  }
}
