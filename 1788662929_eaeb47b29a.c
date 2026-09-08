#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int value;
} Item;

typedef struct {
    Item items[MAX];
    int count;
} Bag;

Bag* createBag() {
    Bag* bag = (Bag*)malloc(sizeof(Bag));
    bag->count = 0;
    return bag;
}

void addItem(Bag* bag, Item item) {
    if (bag->count < MAX) {
        bag->items[bag->count] = item;
        bag->count++;
    }
}

Item* searchItem(Bag* bag, int value) {
    for (int i = 0; i < bag->count; i++) {
        if (bag->items[i].value == value) {
            return &bag->items[i];
        }
    }
    return NULL;
}

void freeBag(Bag* bag) {
    free(bag);
}

int main() {
    Bag* bag = createBag();
    Item item1 = {10};
    Item item2 = {20};
    addItem(bag, item1);
    addItem(bag, item2);

    Item* foundItem = searchItem(bag, 20);
    if (foundItem != NULL) {
        printf("Item found: %d\n", foundItem->value);
    } else {
        printf("Item not found\n");
    }

    freeBag(bag);
    return 0;
}