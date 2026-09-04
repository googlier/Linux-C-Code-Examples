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
} Container;

void addItem(Container *container, Item item) {
    if (container->count < ARRAY_SIZE) {
        container->items[container->count++] = item;
    } else {
        printf("Container is full!\n");
    }
}

void removeItem(Container *container, int index) {
    if (index >= 0 && index < container->count) {
        for (int i = index; i < container->count - 1; i++) {
            container->items[i] = container->items[i + 1];
        }
        container->count--;
    } else {
        printf("Invalid index!\n");
    }
}

void printContainer(Container *container) {
    for (int i = 0; i < container->count; i++) {
        printf("%d ", container->items[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Container myContainer;
    myContainer.count = 0;

    for (int i = 0; i < 20; i++) {
        Item newItem;
        newItem.value = rand() % 100;
        addItem(&myContainer, newItem);
    }

    printContainer(&myContainer);

    removeItem(&myContainer, 10);

    printContainer(&myContainer);

    return 0;
}