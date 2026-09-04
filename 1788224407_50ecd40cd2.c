#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void initializeArray(int *array, int size) {
    for(int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

void printArray(int *array, int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void swap(int *xp, int *yp) {
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

void selectionSort(int *array, int size) {
    int i, j, min_idx;

    for (i = 0; i < size-1; i++) {
        min_idx = i;
        for (j = i+1; j < size; j++)
          if (array[j] < array[min_idx])
            min_idx = j;

        swap(&array[min_idx], &array[i]);
    }
}

int main() {
    srand(time(0));
    int array[SIZE];

    initializeArray(array, SIZE);
    printArray(array, SIZE);

    selectionSort(array, SIZE);
    printArray(array, SIZE);

    return 0;
}