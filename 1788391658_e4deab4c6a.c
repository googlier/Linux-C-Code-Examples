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
} Container;

void initializeContainer(Container *container) {
    container->count = 0;
}

void addItem(Container *container, int value) {
    if (container->count < ARRAY_SIZE) {
        container->items[container->count].value = value;
        container->count++;
    }
}

int searchItem(Container *container, int value) {
    for (int i = 0; i < container->count; i++) {
        if (container->items[i].value == value) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Container container;
    initializeContainer(&container);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addItem(&container, rand() % 100);
    }

    int searchValue = rand() % 100;
    int index = searchItem(&container, searchValue);

    if (index != -1) {
        printf("Item found at index: %d\n", index);
    } else {
        printf("Item not found\n");
    }

    return 0;
}