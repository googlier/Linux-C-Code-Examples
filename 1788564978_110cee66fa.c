#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *array;
    int size;
} ArrayContainer;

void initializeArray(ArrayContainer *container, int size) {
    container->array = (int *)malloc(size * sizeof(int));
    container->size = size;
}

void fillArray(ArrayContainer *container) {
    srand(time(NULL));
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

void destroyArray(ArrayContainer *container) {
    free(container->array);
}

int main() {
    ArrayContainer container;
    initializeArray(&container, ARRAY_SIZE);
    fillArray(&container);
    printf("Original array: ");
    printArray(&container);

    // Applying Singleton design pattern
    static ArrayContainer *instance = NULL;
    if (instance == NULL) {
        instance = &container;
    }

    printf("Singleton array: ");
    printArray(instance);

    destroyArray(&container);
    return 0;
}