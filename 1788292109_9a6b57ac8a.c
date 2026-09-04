#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Bag;

void initBag(Bag *bag) {
    bag->count = 0;
}

void addElement(Bag *bag, int element) {
    if (bag->count < ARRAY_SIZE) {
        bag->data[bag->count++] = element;
    }
}

int removeElement(Bag *bag) {
    if (bag->count > 0) {
        return bag->data[--bag->count];
    }
    return -1;
}

void printBag(Bag *bag) {
    printf("Bag contains: ");
    for (int i = 0; i < bag->count; i++) {
        printf("%d ", bag->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Bag myBag;
    initBag(&myBag);

    for (int i = 0; i < 5; i++) {
        addElement(&myBag, rand() % 100);
    }

    printBag(&myBag);

    for (int i = 0; i < 3; i++) {
        printf("Removed: %d\n", removeElement(&myBag));
    }

    printBag(&myBag);

    return 0;
}