// Esame, tappa 2: il ciclo sulle coppie di campioni vicini, (0, 1), (1, 2), ...
// Per ora si stampa la velocità di ogni coppia, per controllarla con il calcolo fatto a mano.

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

  // con 6 campioni ci sono 5 coppie: i si ferma a 4, perché si legge anche angle[i + 1].
  // size - 1 si può scrivere solo perché sopra abbiamo escluso size < 2 (size è unsigned)
  for (unsigned i = 0; i < size - 1; i++)
  {
    double speed = (angle[i + 1] - angle[i]) / dt;
    printf("coppia (%u, %u): %.1f gradi al secondo\n", i, i + 1, speed);
  }

  return 0;
}
