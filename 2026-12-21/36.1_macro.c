/*
  Macro: il preprocessore sostituisce il nome della macro con il suo contenuto, prima di compilare.
  Le parentesi attorno a x servono: senza, QUADRATO(a + 1) diventerebbe a + 1 * a + 1.
*/
#include <stdio.h>

#define QUADRATO(x) ((x) * (x))

int main()
{
  int a = -3;
  printf("(%d)^2 = %d\n", a, QUADRATO(a));
  printf("(%d)^2 = %d\n", a + 1, QUADRATO(a + 1));

  return 0;
}
