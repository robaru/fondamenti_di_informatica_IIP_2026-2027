#include <stdio.h>

int count_glitches(const double angle[], int size, double dt, double max_speed);

int main()
{
  double angle[6] = {0.0, 30.0, 30.0, 70.0, 10.0, 10.0};

  int glitch = count_glitches(angle, 6, 0.25, 120.0);
  printf("glitch: %d (atteso 2)\n", glitch);

  return 0;
}

int count_glitches(const double angle[], int size, double dt, double max_speed)
{
  if ((size < 2) || (dt <= 0) || (max_speed <=0))
    return 0;

  int count = 0;

  for(int i = 0; i < size - 2; i++)
  {
    double diff = angle[i+1] - angle[i];

    if(diff < 0)
      diff = -diff;

    if (diff/dt > max_speed)
    {
      count++;
    }
  }

  return count;
}
