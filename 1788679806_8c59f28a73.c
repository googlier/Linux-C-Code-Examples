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
} Bag;

Bag* create_bag(int capacity) {
    Bag* bag = (Bag*)malloc(sizeof(Bag));
    bag->items = (Item*)malloc(capacity * sizeof(Item));
    bag->capacity = capacity;
    bag->size = 0;
    return bag;
}

void add_item(Bag* bag, int value) {
    if (bag->size < bag->capacity) {
        bag->items[bag->size].value = value;
        bag->size++;
    }
}

void destroy_bag(Bag* bag) {
    free(bag->items);
    free(bag);
}

int main() {
    srand(time(NULL));
    int capacity = rand() % 10 + 1;
    Bag* bag = create_bag(capacity);
    for (int i = 0; i < capacity; i++) {
        add_item(bag, rand() % 100);
    }
    destroy_bag(bag);
    return 0;
}