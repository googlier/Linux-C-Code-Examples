#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Item;

typedef struct {
    Item items[ARRAY_SIZE];
    int count;
} Bag;

void addItem(Bag *bag, int value) {
    if (bag->count < ARRAY_SIZE) {
        bag->items[bag->count].value = value;
        bag->count++;
    }
}

void shuffleBag(Bag *bag) {
    srand(time(NULL));
    for (int i = bag->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Item temp = bag->items[i];
        bag->items[i] = bag->items[j];
        bag->items[j] = temp;
    }
}

int main() {
    Bag bag;
    bag.count = 0;

    for (int i = 1; i <= 100; i++) {
        addItem(&bag, i);
    }

    shuffleBag(&bag);

    for (int i = 0; i < bag.count; i++) {
        printf("%d ", bag.items[i].value);
    }

    return 0;
}