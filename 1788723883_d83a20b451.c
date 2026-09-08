#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* singletonGetInstance(void (*constructor)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = constructor();
    }
    return instance;
}

typedef struct {
    int data[SIZE];
    int size;
} Array;

Array* arrayCreate() {
    Array* arr = malloc(sizeof(Array));
    arr->size = 0;
    for (int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
    return arr;
}

void arrayPrint(void* instance) {
    Array* arr = (Array*)instance;
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Array* arr = arrayCreate();
    void* instance = singletonGetInstance(arrayCreate);
    arrayPrint(instance);
    free(arr);
    return 0;
}