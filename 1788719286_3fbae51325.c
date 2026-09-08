#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

typedef struct {
    Item* items;
    int capacity;
    int size;
} Array;

Array* create_array(int capacity) {
    Array* array = (Array*)malloc(sizeof(Array));
    array->items = (Item*)malloc(capacity * sizeof(Item));
    array->capacity = capacity;
    array->size = 0;
    return array;
}

void add_item(Array* array, Item item) {
    if (array->size >= array->capacity) {
        array->capacity *= 2;
        array->items = (Item*)realloc(array->items, array->capacity * sizeof(Item));
    }
    array->items[array->size++] = item;
}

void print_array(Array* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->items[i].value);
    }
    printf("\n");
}

void free_array(Array* array) {
    free(array->items);
    free(array);
}

int main() {
    srand(time(NULL));

    Array* array = create_array(5);

    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        add_item(array, item);
    }

    print_array(array);

    free_array(array);

    return 0;
}