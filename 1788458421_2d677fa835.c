#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Data;

typedef struct {
    Data *data;
    int size;
    int capacity;
} Array;

Array* createArray(int initialCapacity) {
    Array *arr = malloc(sizeof(Array));
    arr->data = malloc(initialCapacity * sizeof(Data));
    arr->size = 0;
    arr->capacity = initialCapacity;
    return arr;
}

void resizeArray(Array *arr) {
    arr->capacity *= 2;
    arr->data = realloc(arr->data, arr->capacity * sizeof(Data));
}

void addToArray(Array *arr, int value) {
    if (arr->size == arr->capacity) {
        resizeArray(arr);
    }
    arr->data[arr->size].value = value;
    arr->size++;
}

int main() {
    srand(time(0));
    Array *arr = createArray(2);

    for (int i = 0; i < 10; i++) {
        addToArray(arr, rand() % 100);
    }

    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i].value);
    }

    free(arr->data);
    free(arr);

    return 0;
}