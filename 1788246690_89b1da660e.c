#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

typedef struct {
    Item* items;
    int size;
    int capacity;
} Array;

Array* create_array(int initial_capacity) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->items = (Item*)malloc(initial_capacity * sizeof(Item));
    arr->size = 0;
    arr->capacity = initial_capacity;
    return arr;
}

void add_item(Array* arr, Item item) {
    if (arr->size == arr->capacity) {
        arr->capacity *= 2;
        arr->items = (Item*)realloc(arr->items, arr->capacity * sizeof(Item));
    }
    arr->items[arr->size++] = item;
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->items[i].value);
    }
    printf("\n");
}

void destroy_array(Array* arr) {
    free(arr->items);
    free(arr);
}

int main() {
    srand(time(NULL));
    Array* arr = create_array(5);

    for (int i = 0; i < 10; i++) {
        Item item;
        item.value = rand() % 100;
        add_item(arr, item);
    }

    print_array(arr);

    destroy_array(arr);

    return 0;
}