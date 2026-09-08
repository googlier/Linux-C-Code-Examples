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

Bag* create_bag(int initial_capacity) {
    Bag* bag = malloc(sizeof(Bag));
    bag->items = malloc(initial_capacity * sizeof(Item*));
    bag->count = 0;
    bag->capacity = initial_capacity;
    return bag;
}

void add_item(Bag* bag, Item* item) {
    if (bag->count == bag->capacity) {
        bag->capacity *= 2;
        bag->items = realloc(bag->items, bag->capacity * sizeof(Item*));
    }
    bag->items[bag->count++] = item;
}

void free_bag(Bag* bag) {
    for (int i = 0; i < bag->count; i++) {
        free(bag->items[i]);
    }
    free(bag->items);
    free(bag);
}

Item* get_random_item(Bag* bag) {
    if (bag->count == 0) {
        return NULL;
    }
    int index = rand() % bag->count;
    return bag->items[index];
}

int main() {
    srand(time(0));
    Bag* bag = create_bag(10);

    for (int i = 0; i < 20; i++) {
        Item* item = malloc(sizeof(Item));
        item->value = i;
        add_item(bag, item);
    }

    Item* random_item = get_random_item(bag);
    if (random_item != NULL) {
        printf("Random item value: %d\n", random_item->value);
    } else {
        printf("Bag is empty\n");
    }

    free_bag(bag);
    return 0;
}