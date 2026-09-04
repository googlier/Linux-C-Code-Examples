#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} Array;

typedef struct {
    Array* array;
    int size;
} Container;

void populateArray(Array* arr) {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void displayArray(Array* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

Container* createContainer() {
    Container* container = (Container*)malloc(sizeof(Container));
    container->array = (Array*)malloc(sizeof(Array));
    container->size = ARRAY_SIZE;
    populateArray(container->array);
    return container;
}

void freeContainer(Container* container) {
    free(container->array);
    free(container);
}

int main() {
    Container* container = createContainer();
    printf("Original Array: ");
    displayArray(container->array);

    // Shuffle the array using Fisher-Yates algorithm
    for (int i = container->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = container->array->data[i];
        container->array->data[i] = container->array->data[j];
        container->array->data[j] = temp;
    }

    printf("Shuffled Array: ");
    displayArray(container->array);

    freeContainer(container);
    return 0;
}