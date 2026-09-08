#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
} Item;

typedef struct {
    Item *items;
    int count;
    int capacity;
} Bag;

Bag* create_bag(int initial_capacity) {
    Bag *bag = (Bag*)malloc(sizeof(Bag));
    bag->items = (Item*)malloc(initial_capacity * sizeof(Item));
    bag->count = 0;
    bag->capacity = initial_capacity;
    return bag;
}

void add_item(Bag *bag, int value) {
    if (bag->count >= bag->capacity) {
        bag->capacity *= 2;
        bag->items = (Item*)realloc(bag->items, bag->capacity * sizeof(Item));
    }
    bag->items[bag->count].value = value;
    bag->count++;
}

void destroy_bag(Bag *bag) {
    free(bag->items);
    free(bag);
}

int main() {
    srand(time(0));
    Bag *bag = create_bag(5);

    for (int i = 0; i < MAX_NUM; i++) {
        int random_value = rand() % 100;
        add_item(bag, random_value);
    }

    printf("Bag contains %d items\n", bag->count);

    destroy_bag(bag);

    return 0;
}