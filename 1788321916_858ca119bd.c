#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Factory Design Pattern
typedef struct {
    void (*create)(int *array);
} ArrayFactory;

void createRandomArray(int *array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }
}

void createSortedArray(int *array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = i * 10;
    }
}

ArrayFactory factory = {createRandomArray};

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];

    factory.create(array);

    printf("Array elements: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}