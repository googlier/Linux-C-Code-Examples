#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data;
} Element;

typedef struct {
    Element* array;
    int size;
} Array;

Array* createArray(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->array = (Element*)malloc(size * sizeof(Element));
    arr->size = size;
    return arr;
}

void fillArray(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->array[i].data = rand() % 100;
    }
}

void printArray(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i].data);
    }
    printf("\n");
}

void destroyArray(Array* arr) {
    free(arr->array);
    free(arr);
}

int main() {
    srand(time(NULL));
    Array* arr = createArray(ARRAY_SIZE);
    fillArray(arr);
    printArray(arr);
    destroyArray(arr);
    return 0;
}