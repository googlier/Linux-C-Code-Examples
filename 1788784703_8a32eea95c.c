#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Bag;

void initBag(Bag *bag) {
    bag->count = 0;
}

void add(Bag *bag, int item) {
    if (bag->count < SIZE) {
        bag->data[bag->count++] = item;
    }
}

int removeRandom(Bag *bag) {
    if (bag->count == 0) {
        return -1;
    }
    int index = rand() % bag->count;
    int item = bag->data[index];
    bag->data[index] = bag->data[--bag->count];
    return item;
}

int main() {
    srand(time(NULL));
    Bag bag;
    initBag(&bag);

    for (int i = 1; i <= 15; i++) {
        add(&bag, i);
    }

    printf("Initial bag contents:\n");
    for (int i = 0; i < bag.count; i++) {
        printf("%d ", bag.data[i]);
    }
    printf("\n");

    for (int i = 0; i < 5; i++) {
        int item = removeRandom(&bag);
        if (item != -1) {
            printf("Removed item: %d\n", item);
        } else {
            printf("Bag is empty\n");
        }
    }

    printf("Final bag contents:\n");
    for (int i = 0; i < bag.count; i++) {
        printf("%d ", bag.data[i]);
    }
    printf("\n");

    return 0;
}