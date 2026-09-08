#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    int value;
} Item;

typedef struct {
    Item *items;
    int size;
    int capacity;
} Bag;

Bag *create_bag() {
    Bag *bag = (Bag *)malloc(sizeof(Bag));
    bag->items = (Item *)malloc(10 * sizeof(Item));
    bag->size = 0;
    bag->capacity = 10;
    return bag;
}

void add_item(Bag *bag, Item item) {
    if (bag->size == bag->capacity) {
        bag->capacity *= 2;
        bag->items = (Item *)realloc(bag->items, bag->capacity * sizeof(Item));
    }
    bag->items[bag->size++] = item;
}

void destroy_bag(Bag *bag) {
    free(bag->items);
    free(bag);
}

void shuffle_bag(Bag *bag) {
    srand(time(NULL));
    for (int i = bag->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Item temp = bag->items[i];
        bag->items[i] = bag->items[j];
        bag->items[j] = temp;
    }
}

int main() {
    Bag *bag = create_bag();
    for (int i = 0; i < 10; i++) {
        Item item = {i};
        add_item(bag, item);
    }
    shuffle_bag(bag);
    for (int i = 0; i < bag->size; i++) {
        printf("%d ", bag->items[i].value);
    }
    printf("\n");
    destroy_bag(bag);
    return 0;
}