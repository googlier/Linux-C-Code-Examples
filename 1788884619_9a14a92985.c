#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Item;

typedef struct {
    Item* items;
    int size;
    int capacity;
} Bag;

Bag* create_bag() {
    Bag* bag = (Bag*)malloc(sizeof(Bag));
    bag->items = (Item*)malloc(10 * sizeof(Item));
    bag->size = 0;
    bag->capacity = 10;
    return bag;
}

void add_item(Bag* bag, Item item) {
    if (bag->size >= bag->capacity) {
        bag->capacity *= 2;
        bag->items = (Item*)realloc(bag->items, bag->capacity * sizeof(Item));
    }
    bag->items[bag->size++] = item;
}

void display_bag(Bag* bag) {
    for (int i = 0; i < bag->size; i++) {
        printf("%d ", bag->items[i].value);
    }
    printf("\n");
}

void destroy_bag(Bag* bag) {
    free(bag->items);
    free(bag);
}

int main() {
    Bag* bag = create_bag();
    Item item1 = {1};
    Item item2 = {2};
    Item item3 = {3};
    add_item(bag, item1);
    add_item(bag, item2);
    add_item(bag, item3);
    display_bag(bag);
    destroy_bag(bag);
    return 0;
}