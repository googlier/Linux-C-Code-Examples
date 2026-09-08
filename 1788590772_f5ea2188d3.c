#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int value;
} Item;

typedef struct {
    Item items[MAX];
    int count;
} Bag;

void initBag(Bag *bag) {
    bag->count = 0;
}

int isEmpty(Bag *bag) {
    return bag->count == 0;
}

void add(Bag *bag, Item item) {
    if (bag->count < MAX) {
        bag->items[bag->count++] = item;
    } else {
        printf("Bag is full!\n");
    }
}

Item removeItem(Bag *bag) {
    if (!isEmpty(bag)) {
        return bag->items[--bag->count];
    } else {
        printf("Bag is empty!\n");
        Item empty = {0};
        return empty;
    }
}

int main() {
    srand(time(NULL));
    Bag myBag;
    initBag(&myBag);

    for (int i = 0; i < 15; i++) {
        Item newItem = {rand() % 100};
        add(&myBag, newItem);
    }

    while (!isEmpty(&myBag)) {
        Item item = removeItem(&myBag);
        printf("Removed item: %d\n", item.value);
    }

    return 0;
}