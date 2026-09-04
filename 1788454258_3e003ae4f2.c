#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

typedef struct {
    Item **items;
    int count;
    int capacity;
} Bag;

void initBag(Bag *bag, int capacity) {
    bag->items = (Item **)malloc(capacity * sizeof(Item *));
    bag->count = 0;
    bag->capacity = capacity;
}

void addBag(Bag *bag, Item *item) {
    if (bag->count < bag->capacity) {
        bag->items[bag->count++] = item;
    }
}

Item* removeBag(Bag *bag) {
    if (bag->count > 0) {
        return bag->items[--bag->count];
    }
    return NULL;
}

void freeBag(Bag *bag) {
    for (int i = 0; i < bag->count; i++) {
        free(bag->items[i]);
    }
    free(bag->items);
    free(bag);
}

int main() {
    srand(time(NULL));

    Bag bag;
    initBag(&bag, 10);

    for (int i = 0; i < 10; i++) {
        Item *item = (Item *)malloc(sizeof(Item));
        item->value = rand() % 100;
        addBag(&bag, item);
    }

    while (1) {
        Item *item = removeBag(&bag);
        if (item == NULL) {
            break;
        }
        printf("Removed item: %d\n", item->value);
        free(item);
    }

    freeBag(&bag);

    return 0;
}