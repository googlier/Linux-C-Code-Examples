```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int length;
} Array;

typedef struct {
    Array* array;
    int index;
} ArrayIterator;

void initArray(Array* arr) {
    arr->length = ARRAY_SIZE;
    for(int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array* arr) {
    for(int i = 0; i < arr->length; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

ArrayIterator* createIterator(Array* arr) {
    ArrayIterator* iter = (ArrayIterator*)malloc(sizeof(ArrayIterator));
    iter->array = arr;
    iter->index = 0;
    return iter;
}

int hasNext(ArrayIterator* iter) {
    return iter->index < iter->array->length;
}

int next(ArrayIterator* iter) {
    int value = iter->array->data[iter->index];
    iter->index++;
    return value;
}

int main() {
    srand(time(NULL));
    Array arr;
    initArray(&arr);
    printArray(&arr);
    ArrayIterator* iter = createIterator(&arr);
    while(hasNext(iter)) {
        printf("%d ", next(iter));
    }
    printf("\n");
    free(iter);
    return 0;
}
```