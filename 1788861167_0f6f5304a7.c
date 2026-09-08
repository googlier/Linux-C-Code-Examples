#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Factory design pattern
typedef struct {
    void (*create)(int, int*);
} Factory;

void createRandomArray(int size, int* array) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
}

void createSortedArray(int size, int* array) {
    for (int i = 0; i < size; i++) {
        array[i] = i;
    }
}

Factory factory = {
    .create = createRandomArray
};

int main() {
    srand(time(NULL));
    int* array = malloc(SIZE * sizeof(int));
    factory.create(SIZE, array);

    printf("Array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    free(array);
    return 0;
}