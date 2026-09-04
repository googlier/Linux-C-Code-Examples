#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Item;

typedef struct {
    Item items[ARRAY_SIZE];
    int count;
} Bag;

void addItem(Bag *bag, Item item) {
    if (bag->count < ARRAY_SIZE) {
        bag->items[bag->count++] = item;
    }
}

Item* findItem(Bag *bag, int value) {
    for (int i = 0; i < bag->count; i++) {
        if (bag->items[i].value == value) {
            return &bag->items[i];
        }
    }
    return NULL;
}

void destroyBag(Bag *bag) {
    bag->count = 0;
}

int main() {
    srand(time(NULL));
    Bag bag;
    destroyBag(&bag);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        Item item = {rand() % 100};
        addItem(&bag, item);
    }

    int searchValue = rand() % 100;
    Item *result = findItem(&bag, searchValue);

    if (result != NULL) {
        printf("Found item with value: %d\n", result->value);
    } else {
        printf("Item not found\n");
    }

    destroyBag(&bag);
    return 0;
}