#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Item;

typedef struct {
    Item items[SIZE];
    int count;
} Bag;

void initBag(Bag *bag) {
    bag->count = 0;
}

void addItem(Bag *bag, int value) {
    if (bag->count < SIZE) {
        bag->items[bag->count].value = value;
        bag->count++;
    }
}

int getRandomItem(Bag *bag) {
    if (bag->count > 0) {
        return bag->items[rand() % bag->count].value;
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Bag bag;
    initBag(&bag);

    addItem(&bag, 10);
    addItem(&bag, 20);
    addItem(&bag, 30);

    printf("Random item: %d\n", getRandomItem(&bag));

    return 0;
}