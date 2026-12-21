// Esame, tappa 8: find_song cerca il primo brano di un autore e ritorna il suo nodo, o NULL.
// Due stringhe si confrontano con strcmp: == confronta gli indirizzi, non le lettere.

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

// funzioni per provare il programma
void print_list(struct Node *head);
void delete_list(struct Node *head);

// funzioni dell'esercizio
int shorten(struct Node *head);
struct Node *remove_song(struct Node *head, const char title[], const char artist[]);
struct Node *find_song(struct Node *head, const char artist[]);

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

  int mod = shorten(head);
  printf("brani accorciati: %d (atteso 2)\n", mod);
  print_list(head);
  printf("lista vuota: %d (atteso 0)\n", shorten(NULL));

  head = remove_song(head, "Please Mr. Postman", "The Beatles");
  head = remove_song(head, "Please Mr. Postman", "The Marvelettes");
  print_list(head);

  struct Node *brano = find_song(head, "Pink Floyd");
  if (brano != NULL)
  {
    printf("trovato: %s di %s, %.0f s\n", brano->title, brano->artist, brano->duration);
  }

  brano = find_song(head, "Queen");
  if (brano == NULL)
  {
    printf("nessun brano dei Queen\n");
  }

  delete_list(head);

  return 0;
}

// Dimezza i brani più lunghi di 300 secondi e ritorna quanti ne ha accorciati
int shorten(struct Node *head)
{
  int accorciati = 0;
  struct Node *current = head;

  // non so quanti nodi ci sono: while fino a NULL
  while (current != NULL)
  {
    // > e non >=: Grapevine dura 300 s e resta com'è
    if (current->duration > 300.0)
    {
      current->duration = current->duration / 2.0;
      accorciati++;
    }
    current = current->next;
  }

  // ogni nodo si guarda una volta sola: un brano accorciato non si accorcia di nuovo
  return accorciati;
}

// Toglie il brano con quel titolo e quell'autore e ritorna la testa, che può cambiare
struct Node *remove_song(struct Node *head, const char title[], const char artist[])
{
  // lista vuota: niente da togliere (senza questo controllo head->title fa crashare il programma)
  if (head == NULL)
  {
    return NULL;
  }

  // il brano è il primo: la testa cambia, e non c'è un nodo prima
  if (strcmp(head->title, title) == 0 && strcmp(head->artist, artist) == 0)
  {
    return remove_head(head);
  }

  // altrimenti si guarda sempre il nodo DOPO prev: per toglierlo serve il nodo prima
  struct Node *prev = head;
  while (prev->next != NULL)
  {
    // strcmp restituisce 0 se le due stringhe sono uguali: devono coincidere titolo E autore
    if (strcmp(prev->next->title, title) == 0 && strcmp(prev->next->artist, artist) == 0)
    {
      remove_after(prev);
      return head;
    }
    prev = prev->next;
  }

  // brano non trovato: la lista resta com'è
  return head;
}

// Ritorna il primo brano di quell'autore, oppure NULL se non ce ne sono
struct Node *find_song(struct Node *head, const char artist[])
{
  struct Node *current = head;

  while (current != NULL)
  {
    // == confronterebbe gli indirizzi dei due array, non le lettere: serve strcmp
    if (strcmp(current->artist, artist) == 0)
    {
      return current;
    }
    current = current->next;
  }

  // arrivati in fondo: nessun brano di quell'autore
  return NULL;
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
