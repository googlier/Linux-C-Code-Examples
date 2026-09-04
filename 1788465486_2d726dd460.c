#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int value;
} Item;

typedef struct {
    Item items[MAX_SIZE];
    int count;
} Container;

void initialize(Container *c) {
    c->count = 0;
}

void add(Container *c, Item item) {
    if (c->count < MAX_SIZE) {
        c->items[c->count++] = item;
    }
}

void shuffle(Container *c) {
    srand(time(NULL));
    for (int i = c->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Item temp = c->items[i];
        c->items[i] = c->items[j];
        c->items[j] = temp;
    }
}

void display(Container *c) {
    for (int i = 0; i < c->count; i++) {
        printf("%d ", c->items[i].value);
    }
    printf("\n");
}

int main() {
    Container container;
    initialize(&container);

    for (int i = 0; i < 10; i++) {
        Item item = {i};
        add(&container, item);
    }

    shuffle(&container);

    display(&container);

    return 0;
}