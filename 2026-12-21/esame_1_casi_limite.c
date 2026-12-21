// Esame, tappa 1: i casi limite, scritti in cima alla funzione.
// Basta che uno sia vero per non poter calcolare niente: si restituisce 0 e si esce subito.

#include <stdio.h>

int count_glitches(const double angle[], unsigned size, double dt, double max_speed);

int main()
{
  // l'esempio del testo: angoli in gradi, un campione ogni 0.25 secondi
  double angle[6] = {0.0, 30.0, 30.0, 70.0, 10.0, 10.0};

  int glitch = count_glitches(angle, 6, 0.25, 120.0);
  printf("glitch: %d (atteso 2)\n", glitch);

  // casi limite: devono restituire tutti 0
  printf("un solo campione: %d (atteso 0)\n", count_glitches(angle, 1, 0.25, 120.0));
  printf("dt = 0: %d (atteso 0)\n", count_glitches(angle, 6, 0.0, 120.0));
  printf("max_speed = 0: %d (atteso 0)\n", count_glitches(angle, 6, 0.25, 0.0));

  return 0;
}

// Conta quante volte la testa "gira" più veloce di max_speed tra un campione e il successivo
int count_glitches(const double angle[], unsigned size, double dt, double max_speed)
{
  // || e non &&: basta UNO di questi casi
  if (size < 2 || dt <= 0 || max_speed <= 0)
  {
    return 0;
  }

  return 0;
}
