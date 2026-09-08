#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

typedef struct {
    Item *items;
    int count;
    int capacity;
} Bag;

Bag* createBag(int initialCapacity) {
    Bag *bag = (Bag*)malloc(sizeof(Bag));
    bag->items = (Item*)malloc(initialCapacity * sizeof(Item));
    bag->count = 0;
    bag->capacity = initialCapacity;
    return bag;
}

void add(Bag *bag, int value) {
    if (bag->count == bag->capacity) {
        bag->capacity *= 2;
        bag->items = (Item*)realloc(bag->items, bag->capacity * sizeof(Item));
    }
    bag->items[bag->count].value = value;
    bag->count++;
}

void shuffle(Bag *bag) {
    srand(time(NULL));
    for (int i = bag->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Item temp = bag->items[i];
        bag->items[i] = bag->items[j];
        bag->items[j] = temp;
    }
}

void printBag(Bag *bag) {
    for (int i = 0; i < bag->count; i++) {
        printf("%d ", bag->items[i].value);
    }
    printf("\n");
}

int main() {
    Bag *bag = createBag(5);
    add(bag, 1);
    add(bag, 2);
    add(bag, 3);
    add(bag, 4);
    add(bag, 5);
    add(bag, 6);
    printBag(bag);
    shuffle(bag);
    printBag(bag);
    free(bag->items);
    free(bag);
    return 0;
}