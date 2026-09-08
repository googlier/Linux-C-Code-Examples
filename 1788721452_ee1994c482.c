#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Item;

typedef struct {
    Item *items;
    int size;
    int capacity;
} Bag;

Bag *createBag(int capacity) {
    Bag *bag = (Bag *)malloc(sizeof(Bag));
    bag->items = (Item *)malloc(capacity * sizeof(Item));
    bag->size = 0;
    bag->capacity = capacity;
    return bag;
}

void addItem(Bag *bag, Item item) {
    if (bag->size < bag->capacity) {
        bag->items[bag->size++] = item;
    }
}

void shuffleItems(Item *items, int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Item temp = items[i];
        items[i] = items[j];
        items[j] = temp;
    }
}

Item drawRandomItem(Bag *bag) {
    if (bag->size > 0) {
        int index = rand() % bag->size;
        Item item = bag->items[index];
        for (int i = index; i < bag->size - 1; i++) {
            bag->items[i] = bag->items[i + 1];
        }
        bag->size--;
        return item;
    }
    Item emptyItem = {0};
    return emptyItem;
}

int main() {
    Bag *bag = createBag(ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        Item item = {i};
        addItem(bag, item);
    }

    shuffleItems(bag->items, ARRAY_SIZE);

    printf("Shuffled Items:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", bag->items[i].value);
    }
    printf("\n");

    printf("Random Item Drawn: %d\n", drawRandomItem(bag).value);

    free(bag->items);
    free(bag);
    return 0;
}