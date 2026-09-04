#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *arr;
    int size;
} Array;

typedef struct {
    int value;
    Array *array;
} Singleton;

Array* createArray(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->arr = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void populateArray(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        arr->arr[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->arr[i]);
    }
    printf("\n");
}

Singleton* getSingleton() {
    static Singleton *instance = NULL;
    if(instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->array = createArray(SIZE);
        populateArray(instance->array);
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getSingleton();
    printf("Singleton Value: %d\n", singleton->value);
    printf("Singleton Array: ");
    printArray(singleton->array);
    return 0;
}