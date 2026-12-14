/*
  fscanf legge dal file valori formattati, come scanf dalla tastiera.
  Leggiamo il CSV dei voti del compitino e mettiamo ogni studente in un nodo di una
  lista concatenata (come in 33.3). Poi scorriamo la lista per calcolare la media
  e contare quanti studenti hanno ottenuto 0, 1 o 2 punti bonus per l'esame.
*/

#include <stdio.h>
#include <stdlib.h>

// Un nodo contiene i dati di uno studente (una riga del CSV) e l'indirizzo del nodo successivo
struct Node
{
  int matricola;
  float voto;
  int finale;
  int bonus;
  struct Node *next;
};

struct Node *new_node(int matricola, float voto, int finale, int bonus);
struct Node *insert_tail(struct Node *head, int matricola, float voto, int finale, int bonus);
void delete_list(struct Node *head);

int main()
{
  // Voti veri del compitino; le matricole sono inventate
  FILE *fp = fopen("voti.csv", "r");

  if (fp == NULL)
  {
    printf("Errore: impossibile aprire il file\n");
    return 1;
  }

  // La prima riga è l'intestazione (matricola,voto,finale,bonus): la leggiamo e la scartiamo
  char intestazione[100];
  fgets(intestazione, 100, fp);

  struct Node *head = NULL;
  int matricola;
  float voto;
  int finale;
  int bonus;

  // Le virgole del CSV vanno scritte nel formato.
  // fscanf restituisce quanti valori ha letto: ci fermiamo quando non sono più 4
  while (fscanf(fp, "%d,%f,%d,%d", &matricola, &voto, &finale, &bonus) == 4)
  {
    head = insert_tail(head, matricola, voto, finale, bonus);
  }

  fclose(fp);

  // Il file è chiuso: da qui in poi lavoriamo solo con la lista in memoria
  int studenti = 0;
  float somma = 0;
  int conta_bonus[3] = {0, 0, 0}; // conta_bonus[b] = quanti studenti hanno b punti bonus

  struct Node *p = head;
  while (p != NULL)
  {
    printf("%d: voto %.2f, finale %d, bonus %d\n", p->matricola, p->voto, p->finale, p->bonus);

    studenti++;
    somma = somma + p->voto;
    conta_bonus[p->bonus]++;

    p = p->next;
  }

  printf("\nStudenti: %d\n", studenti);
  printf("Media: %.2f\n", somma / studenti);
  for (int b = 0; b < 3; b++)
  {
    printf("Bonus %d: %d studenti\n", b, conta_bonus[b]);
  }

  delete_list(head);

  return 0;
}

// Crea un nodo nella memoria dinamica; non è ancora collegato a nessun altro nodo
struct Node *new_node(int matricola, float voto, int finale, int bonus)
{
  struct Node *node = (struct Node *)malloc(sizeof(struct Node));

  node->matricola = matricola;
  node->voto = voto;
  node->finale = finale;
  node->bonus = bonus;
  node->next = NULL;

  return node;
}

// Aggiunge il nodo dopo l'ultimo; ritorna la testa (che cambia solo se la lista era vuota)
struct Node *insert_tail(struct Node *head, int matricola, float voto, int finale, int bonus)
{
  // lista vuota: il nuovo nodo è anche la testa
  if (head == NULL)
  {
    return new_node(matricola, voto, finale, bonus);
  }

  // si cerca l'ultimo nodo: è quello con next uguale a NULL
  struct Node *p = head;
  while (p->next != NULL)
  {
    p = p->next;
  }

  p->next = new_node(matricola, voto, finale, bonus);

  return head;
}

// Libera i nodi uno alla volta
void delete_list(struct Node *head)
{
  while (head != NULL)
  {
    struct Node *current = head;
    head = head->next; // ci si sposta avanti PRIMA di fare free
    free(current);
  }
}
