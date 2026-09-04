#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *array;
    int size;
} Array;

typedef struct {
    Array *array;
} ArrayManager;

ArrayManager* createArrayManager(int size) {
    ArrayManager *manager = (ArrayManager*)malloc(sizeof(ArrayManager));
    manager->array = (Array*)malloc(size * sizeof(Array));
    manager->array->size = size;
    manager->array->array = (int*)malloc(size * sizeof(int));
    return manager;
}

void fillArrayRandomly(Array *array) {
    srand(time(NULL));
    for (int i = 0; i < array->size; i++) {
        array->array[i] = rand() % 100;
    }
}

void printArray(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->array[i]);
    }
    printf("\n");
}

void freeArrayManager(ArrayManager *manager) {
    free(manager->array->array);
    free(manager->array);
    free(manager);
}

int main() {
    ArrayManager *manager = createArrayManager(ARRAY_SIZE);
    fillArrayRandomly(manager->array);
    printArray(manager->array);
    freeArrayManager(manager);
    return 0;
}