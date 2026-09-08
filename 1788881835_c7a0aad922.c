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

void printBag(Bag *bag) {
    printf("Bag contains:\n");
    for (int i = 0; i < bag->count; i++) {
        printf("%d ", bag->items[i].value);
    }
    printf("\n");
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
    Bag bag = {0};
    Item items[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        items[i].value = i + 1;
    }

    shuffleArray(items, ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addItem(&bag, items[i]);
    }

    printBag(&bag);

    return 0;
}