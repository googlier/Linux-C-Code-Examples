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

void initializeBag(Bag *bag) {
    bag->count = 0;
}

void addItem(Bag *bag, Item item) {
    if (bag->count < ARRAY_SIZE) {
        bag->items[bag->count++] = item;
    } else {
        printf("Bag is full!\n");
    }
}

Item removeItem(Bag *bag) {
    if (bag->count > 0) {
        return bag->items[--bag->count];
    } else {
        printf("Bag is empty!\n");
        return (Item){0};
    }
}

void shuffleArray(Item *array, int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Item temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    Bag bag;
    initializeBag(&bag);

    Item items[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        items[i].value = i + 1;
        addItem(&bag, items[i]);
    }

    shuffleArray(items, ARRAY_SIZE);

    while (bag.count > 0) {
        Item item = removeItem(&bag);
        printf("Removed item: %d\n", item.value);
    }

    return 0;
}