#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

typedef struct {
    Item** items;
    int size;
    int capacity;
} Bag;

Bag* create_bag(int initial_capacity) {
    Bag* bag = malloc(sizeof(Bag));
    bag->items = malloc(initial_capacity * sizeof(Item*));
    bag->size = 0;
    bag->capacity = initial_capacity;
    return bag;
}

void add_item(Bag* bag, Item* item) {
    if (bag->size == bag->capacity) {
        bag->capacity *= 2;
        bag->items = realloc(bag->items, bag->capacity * sizeof(Item*));
    }
    bag->items[bag->size++] = item;
}

Item* create_item(int value) {
    Item* item = malloc(sizeof(Item));
    item->value = value;
    return item;
}

void free_bag(Bag* bag) {
    for (int i = 0; i < bag->size; i++) {
        free(bag->items[i]);
    }
    free(bag->items);
    free(bag);
}

int main() {
    srand(time(NULL));
    Bag* bag = create_bag(2);

    for (int i = 0; i < 5; i++) {
        Item* item = create_item(rand() % 100);
        add_item(bag, item);
    }

    for (int i = 0; i < bag->size; i++) {
        printf("%d ", bag->items[i]->value);
    }

    free_bag(bag);
    return 0;
}