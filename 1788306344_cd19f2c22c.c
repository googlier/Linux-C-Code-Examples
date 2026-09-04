#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int arraySize = rand() % 10 + 1;
    int *array = (int *)malloc(arraySize * sizeof(int));
    int i, j, temp;

    for (i = 0; i < arraySize; i++) {
        array[i] = rand() % 100;
    }

    printf("Original array: ");
    for (i = 0; i < arraySize; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    for (i = 0; i < arraySize - 1; i++) {
        for (j = 0; j < arraySize - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }

    printf("Sorted array: ");
    for (i = 0; i < arraySize; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    free(array);
    return 0;
}