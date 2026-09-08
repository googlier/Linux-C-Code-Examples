#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int* findMaxElement(int* array, int size, int* maxIndex) {
    *maxIndex = 0;
    for (int i = 1; i < size; i++) {
        if (array[i] > array[*maxIndex]) {
            *maxIndex = i;
        }
    }
    return array + *maxIndex;
}

int main() {
    srand(time(NULL));
    int size = rand() % MAX_SIZE + 1;
    int array[MAX_SIZE];

    for (int i = 0; i < size; i++) {
        array[i] = rand() % 1000;
    }

    int maxIndex;
    int* maxElement = findMaxElement(array, size, &maxIndex);

    printf("Array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    printf("Max element: %d\n", *maxElement);
    printf("Index of max element: %d\n", maxIndex);

    return 0;
}