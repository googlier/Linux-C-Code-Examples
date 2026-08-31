```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *elements;
    int size;
} Array;

Array* createArray(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->elements = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fillArrayWithRandom(Array *arr) {
    srand(time(NULL));
    for(int i = 0; i < arr->size; i++) {
        arr->elements[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for(int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

int main() {
    Array *arr = createArray(MAX_SIZE);
    fillArrayWithRandom(arr);
    printf("Random Array: ");
    printArray(arr);
    free(arr->elements);
    free(arr);
    return 0;
}
```