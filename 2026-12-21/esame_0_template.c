// Esame, tappa 0: la firma copiata dal testo e un main che la prova con l'esempio.
// La funzione non fa ancora niente: prima si scrive cosa ci si aspetta (2), poi la funzione.

#include <stdio.h>

int count_glitches(const double angle[], unsigned size, double dt, double max_speed);

int main()
{
  // l'esempio del testo: angoli in gradi, un campione ogni 0.25 secondi
  double angle[6] = {0.0, 30.0, 30.0, 70.0, 10.0, 10.0};

  int glitch = count_glitches(angle, 6, 0.25, 120.0);
  printf("glitch: %d (atteso 2)\n", glitch);

  return 0;
}

// Conta quante volte la testa "gira" più veloce di max_speed tra un campione e il successivo
int count_glitches(const double angle[], unsigned size, double dt, double max_speed)
{
  return 0;
}
