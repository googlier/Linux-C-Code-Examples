#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data;
} Item;

typedef struct {
    Item *items;
    int size;
    int capacity;
} Array;

void initArray(Array *arr) {
    arr->items = (Item *)malloc(ARRAY_SIZE * sizeof(Item));
    arr->size = 0;
    arr->capacity = ARRAY_SIZE;
}

void insertArray(Array *arr, Item item) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->items = (Item *)realloc(arr->items, arr->capacity * sizeof(Item));
    }
    arr->items[arr->size++] = item;
}

void freeArray(Array *arr) {
    free(arr->items);
}

int main() {
    srand(time(0));
    Array array;
    initArray(&array);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        Item item = {rand() % 100};
        insertArray(&array, item);
    }

    printf("Random numbers in array: ");
    for (int i = 0; i < array.size; i++) {
        printf("%d ", array.items[i].data);
    }
    printf("\n");

    freeArray(&array);
    return 0;
}