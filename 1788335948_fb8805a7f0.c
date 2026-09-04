#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100000

typedef struct {
    int value;
} Item;

typedef struct {
    Item *items;
    int size;
} Bag;

Bag* createBag(int size) {
    Bag *bag = (Bag*)malloc(sizeof(Bag));
    bag->items = (Item*)malloc(size * sizeof(Item));
    bag->size = size;
    return bag;
}

void addItem(Bag *bag, int value) {
    if (bag->size > 0) {
        bag->items[--bag->size].value = value;
    }
}

int getItem(Bag *bag) {
    if (bag->size < ARRAY_SIZE) {
        return bag->items[bag->size++].value;
    }
    return -1;
}

void destroyBag(Bag *bag) {
    free(bag->items);
    free(bag);
}

int main() {
    srand(time(NULL));
    Bag *bag = createBag(ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addItem(bag, rand());
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        int item = getItem(bag);
        if (item == -1) {
            printf("Bag is empty\n");
            break;
        }
        printf("%d\n", item);
    }

    destroyBag(bag);
    return 0;
}