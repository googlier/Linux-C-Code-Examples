#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    int size;
} Array;

typedef struct {
    Array *array;
    int (*get)(struct Array *, int);
} ArrayProxy;

int getDirect(Array *arr, int index) {
    return arr->data[index];
}

int getReversed(Array *arr, int index) {
    return arr->data[arr->size - 1 - index];
}

int main() {
    srand(time(NULL));
    Array arr = {malloc(sizeof(int) * 10), 10};
    for (int i = 0; i < 10; i++) {
        arr.data[i] = rand() % 100;
    }

    ArrayProxy proxy = {&arr, getReversed};

    for (int i = 0; i < 10; i++) {
        printf("Element at %d is %d\n", i, proxy.get(proxy.array, i));
    }

    free(arr.data);
    return 0;
}