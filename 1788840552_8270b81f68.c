#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Item;

typedef struct {
    Item *items;
    int size;
    int capacity;
} Array;

Array* createArray() {
    Array *array = (Array*)malloc(sizeof(Array));
    array->items = (Item*)malloc(ARRAY_SIZE * sizeof(Item));
    array->size = 0;
    array->capacity = ARRAY_SIZE;
    return array;
}

void insertItem(Array *array, Item item) {
    if (array->size == array->capacity) {
        array->capacity *= 2;
        array->items = (Item*)realloc(array->items, array->capacity * sizeof(Item));
    }
    array->items[array->size++] = item;
}

void shuffleArray(Array *array) {
    srand(time(NULL));
    for (int i = array->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Item temp = array->items[i];
        array->items[i] = array->items[j];
        array->items[j] = temp;
    }
}

void printArray(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->items[i].value);
    }
    printf("\n");
}

int main() {
    Array *array = createArray();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        Item item = {i};
        insertItem(array, item);
    }
    shuffleArray(array);
    printArray(array);
    free(array->items);
    free(array);
    return 0;
}