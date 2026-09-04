#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int value;
} Item;

typedef struct {
    Item *items;
    int size;
} Bag;

Bag* create_bag() {
    Bag *bag = (Bag*)malloc(sizeof(Bag));
    bag->items = (Item*)malloc(SIZE * sizeof(Item));
    bag->size = 0;
    return bag;
}

void add_item(Bag *bag, int value) {
    if (bag->size < SIZE) {
        bag->items[bag->size].value = value;
        bag->size++;
    }
}

void shuffle_bag(Bag *bag) {
    srand(time(NULL));
    for (int i = bag->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Item temp = bag->items[i];
        bag->items[i] = bag->items[j];
        bag->items[j] = temp;
    }
}

void print_bag(Bag *bag) {
    for (int i = 0; i < bag->size; i++) {
        printf("%d ", bag->items[i].value);
    }
    printf("\n");
}

int main() {
    Bag *bag = create_bag();
    for (int i = 0; i < 10; i++) {
        add_item(bag, i);
    }
    shuffle_bag(bag);
    print_bag(bag);
    free(bag->items);
    free(bag);
    return 0;
}