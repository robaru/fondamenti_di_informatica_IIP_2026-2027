#include <stdio.h>
#include <stdlib.h>

void printArray(int arr[], unsigned int size)
{
  for (int i = 0; i < size; i++)
  {
    //printf("%d ", *(arr+i));
    printf("%d ", arr[i]);
  }
  printf("\n");
}

int main()
{
  unsigned int size;

  printf("Enter the number of elements: ");
  scanf("%u", &size);

  printf("Allocating %u elements\n", size);
  int *my_array = (int *)malloc(size * sizeof(int));

  if (my_array == NULL)
  {
    printf("Call to malloc() failed\n");
    return 1;
  }

  printf("The array contains the elements: ");
  printArray(my_array, size);

  printf("Updating elements...\n");

  for (int i = 0; i < size; i++)
  {
    my_array[i] = 2 * i + 1;
  }

  printf("The array contains the elements: ");
  printArray(my_array, size);

  free(my_array);

  return 0;
}

