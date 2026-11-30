#include <stdio.h>
#include <stdlib.h>

void printArray(int arr[], unsigned int size);

int main()
{
  unsigned int size;

  printf("Enter the number of elements: ");
  scanf("%u", &size);

  printf("Allocating %u elements\n", size);
  int *array = (int *)calloc(size, sizeof(int));

  if (array == NULL)
  {
    printf("Call to calloc() failed\n");
    return 1;
  }

  for (int i = 0; i < size; i++)
  {
    array[i] = 2 * i + 1;
  }

  printf("The array contains the elements: ");
  printArray(array, size);

  printf("\n\nArray memory pointer before realloc: %p\n\n", array);

  // Incrementa dimensione array
  unsigned int elements_to_add;
  printf("Enter the number of elements to add: ");
  scanf("%u", &elements_to_add);
  size += elements_to_add; //size = size + elements_to_add;

  array = (int *)realloc(array, size * sizeof(int));

  if (array == NULL)
  {
    printf("Call to realloc failed\n");
    return 2;
  }

  printf("Array memory pointer after realloc: %p\n", array);

  // aggiorna valori aggiunti
  for (int i = size - elements_to_add; i < size; i++)
  {
    array[i] = 999;
  }

  printf("The array contains the elements: ");
  printArray(array, size);

  free(array);

  return 0;
}

void printArray(int arr[], unsigned int size)
{
  for (int i = 0; i < size; i++)
  {
    printf("%d ", arr[i]);
  }
  printf("\n");
}
