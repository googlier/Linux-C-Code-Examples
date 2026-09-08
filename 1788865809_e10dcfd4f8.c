#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int number;
    char *name;
} Item;

typedef struct {
    Item *items;
    int size;
    int capacity;
} Array;

Array* create_array(int initial_capacity) {
    Array *array = (Array*)malloc(sizeof(Array));
    array->items = (Item*)malloc(initial_capacity * sizeof(Item));
    array->size = 0;
    array->capacity = initial_capacity;
    return array;
}

void resize_array(Array *array, int new_capacity) {
    array->items = (Item*)realloc(array->items, new_capacity * sizeof(Item));
    array->capacity = new_capacity;
}

void add_item(Array *array, Item item) {
    if (array->size == array->capacity) {
        resize_array(array, array->capacity * 2);
    }
    array->items[array->size++] = item;
}

void print_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d: %s\n", array->items[i].number, array->items[i].name);
    }
}

int main() {
    Array *array = create_array(2);
    Item item1 = {1, "Apple"};
    Item item2 = {2, "Banana"};
    Item item3 = {3, "Cherry"};

    add_item(array, item1);
    add_item(array, item2);
    add_item(array, item3);

    print_array(array);

    free(array->items);
    free(array);

    return 0;
}