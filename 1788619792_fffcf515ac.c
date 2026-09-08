#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *array;
    int size;
} ArrayContainer;

ArrayContainer *createArrayContainer(int size) {
    ArrayContainer *container = (ArrayContainer *)malloc(sizeof(ArrayContainer));
    container->array = (int *)malloc(size * sizeof(int));
    container->size = size;
    return container;
}

void fillArrayRandomly(ArrayContainer *container) {
    for (int i = 0; i < container->size; i++) {
        container->array[i] = rand() % 100;
    }
}

void printArray(ArrayContainer *container) {
    for (int i = 0; i < container->size; i++) {
        printf("%d ", container->array[i]);
    }
    printf("\n");
}

void freeArrayContainer(ArrayContainer *container) {
    free(container->array);
    free(container);
}

int main() {
    srand(time(NULL));
    ArrayContainer *container = createArrayContainer(ARRAY_SIZE);
    fillArrayRandomly(container);
    printArray(container);
    freeArrayContainer(container);
    return 0;
}