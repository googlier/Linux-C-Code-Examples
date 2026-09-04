#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int value;
} Item;

typedef struct {
    Item *items;
    int size;
    int capacity;
} Array;

void initArray(Array *arr, int capacity) {
    arr->items = (Item *)malloc(capacity * sizeof(Item));
    arr->size = 0;
    arr->capacity = capacity;
}

void insertArray(Array *arr, int value) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->items = (Item *)realloc(arr->items, arr->capacity * sizeof(Item));
    }
    arr->items[arr->size].value = value;
    arr->size++;
}

void shuffleArray(Array *arr) {
    srand(time(NULL));
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Item temp = arr->items[i];
        arr->items[i] = arr->items[j];
        arr->items[j] = temp;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->items[i].value);
    }
    printf("\n");
}

int main() {
    Array arr;
    initArray(&arr, MAX);

    for (int i = 0; i < MAX; i++) {
        insertArray(&arr, i + 1);
    }

    shuffleArray(&arr);

    printArray(&arr);

    free(arr.items);

    return 0;
}