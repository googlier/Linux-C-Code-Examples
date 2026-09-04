#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int* array;
    int size;
} Array;

typedef struct {
    Array* array;
    int capacity;
} DynamicArray;

DynamicArray* createDynamicArray(int initialCapacity) {
    DynamicArray* dynamicArray = (DynamicArray*)malloc(sizeof(DynamicArray));
    dynamicArray->array = (Array*)malloc(initialCapacity * sizeof(Array));
    dynamicArray->capacity = initialCapacity;
    return dynamicArray;
}

void addElement(DynamicArray* dynamicArray, Array array) {
    if (dynamicArray->array == NULL) {
        dynamicArray->array = (Array*)malloc(sizeof(Array));
        dynamicArray->capacity = 1;
    }
    if (dynamicArray->array[dynamicArray->size].array == NULL) {
        dynamicArray->array[dynamicArray->size].array = (int*)malloc(MAX_NUM * sizeof(int));
        dynamicArray->array[dynamicArray->size].size = 0;
    }
    dynamicArray->array[dynamicArray->size] = array;
    dynamicArray->size++;
}

void freeDynamicArray(DynamicArray* dynamicArray) {
    for (int i = 0; i < dynamicArray->size; i++) {
        free(dynamicArray->array[i].array);
    }
    free(dynamicArray->array);
    free(dynamicArray);
}

int main() {
    srand(time(0));
    DynamicArray* dynamicArray = createDynamicArray(10);

    for (int i = 0; i < 15; i++) {
        Array array;
        array.array = (int*)malloc(MAX_NUM * sizeof(int));
        array.size = rand() % MAX_NUM;
        for (int j = 0; j < array.size; j++) {
            array.array[j] = rand() % 1000;
        }
        addElement(dynamicArray, array);
    }

    for (int i = 0; i < dynamicArray->size; i++) {
        for (int j = 0; j < dynamicArray->array[i].size; j++) {
            printf("%d ", dynamicArray->array[i].array[j]);
        }
        printf("\n");
    }

    freeDynamicArray(dynamicArray);

    return 0;
}