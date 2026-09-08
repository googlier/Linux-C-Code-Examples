#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

typedef struct {
    Item** items;
    int count;
    int capacity;
} Bag;

Bag* create_bag(int capacity) {
    Bag* bag = (Bag*)malloc(sizeof(Bag));
    bag->items = (Item**)malloc(capacity * sizeof(Item*));
    bag->count = 0;
    bag->capacity = capacity;
    return bag;
}

void add_item(Bag* bag, Item* item) {
    if (bag->count < bag->capacity) {
        bag->items[bag->count++] = item;
    }
}

void shuffle_bag(Bag* bag) {
    srand(time(NULL));
    for (int i = bag->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Item* temp = bag->items[i];
        bag->items[i] = bag->items[j];
        bag->items[j] = temp;
    }
}

void print_bag(Bag* bag) {
    for (int i = 0; i < bag->count; i++) {
        printf("%d ", bag->items[i]->value);
    }
    printf("\n");
}

int main() {
    Bag* bag = create_bag(10);
    for (int i = 0; i < 10; i++) {
        Item* item = (Item*)malloc(sizeof(Item));
        item->value = i + 1;
        add_item(bag, item);
    }
    shuffle_bag(bag);
    print_bag(bag);
    for (int i = 0; i < 10; i++) {
        free(bag->items[i]);
    }
    free(bag->items);
    free(bag);
    return 0;
}