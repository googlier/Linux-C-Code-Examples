#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    int value;
} Item;

typedef struct {
    Item** items;
    int size;
    int capacity;
} Array;

void initArray(Array* arr, int initialCapacity) {
    arr->items = (Item**)malloc(initialCapacity * sizeof(Item*));
    arr->size = 0;
    arr->capacity = initialCapacity;
}

void addItem(Array* arr, Item* item) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->items = (Item**)realloc(arr->items, arr->capacity * sizeof(Item*));
    }
    arr->items[arr->size++] = item;
}

Item* findItem(Array* arr, int value) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->items[i]->value == value) {
            return arr->items[i];
        }
    }
    return NULL;
}

void freeArray(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        free(arr->items[i]);
    }
    free(arr->items);
}

int main() {
    srand(time(NULL));
    Array arr;
    initArray(&arr, 10);

    for (int i = 0; i < 20; i++) {
        Item* item = (Item*)malloc(sizeof(Item));
        item->value = rand() % 100;
        addItem(&arr, item);
    }

    int searchValue = rand() % 100;
    Item* foundItem = findItem(&arr, searchValue);

    if (foundItem != NULL) {
        printf("Found item with value: %d\n", foundItem->value);
    } else {
        printf("Item not found\n");
    }

    freeArray(&arr);
    return 0;
}