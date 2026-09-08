#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

Item* create_item(int value) {
    Item* item = (Item*)malloc(sizeof(Item));
    item->value = value;
    return item;
}

void free_item(Item* item) {
    free(item);
}

typedef struct {
    Item** items;
    int size;
    int capacity;
} Bag;

Bag* create_bag() {
    Bag* bag = (Bag*)malloc(sizeof(Bag));
    bag->items = (Item**)malloc(10 * sizeof(Item*));
    bag->size = 0;
    bag->capacity = 10;
    return bag;
}

void add_item(Bag* bag, Item* item) {
    if (bag->size >= bag->capacity) {
        bag->capacity *= 2;
        bag->items = (Item**)realloc(bag->items, bag->capacity * sizeof(Item*));
    }
    bag->items[bag->size++] = item;
}

void free_bag(Bag* bag) {
    for (int i = 0; i < bag->size; i++) {
        free_item(bag->items[i]);
    }
    free(bag->items);
    free(bag);
}

void print_bag(Bag* bag) {
    printf("Bag contains: ");
    for (int i = 0; i < bag->size; i++) {
        printf("%d ", bag->items[i]->value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Bag* bag = create_bag();
    for (int i = 0; i < 15; i++) {
        Item* item = create_item(rand() % 100);
        add_item(bag, item);
    }
    print_bag(bag);
    free_bag(bag);
    return 0;
}