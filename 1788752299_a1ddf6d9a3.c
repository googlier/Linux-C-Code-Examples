#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int count;
} Bag;

Bag* create_bag() {
    Bag* bag = (Bag*)malloc(sizeof(Bag));
    bag->count = 0;
    return bag;
}

void add(Bag* bag, int item) {
    if (bag->count < SIZE) {
        bag->data[bag->count++] = item;
    }
}

void shuffle(Bag* bag) {
    srand(time(0));
    for (int i = bag->count - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        int temp = bag->data[i];
        bag->data[i] = bag->data[j];
        bag->data[j] = temp;
    }
}

int main() {
    Bag* bag = create_bag();
    for (int i = 0; i < SIZE; ++i) {
        add(bag, i + 1);
    }
    shuffle(bag);
    for (int i = 0; i < bag->count; ++i) {
        printf("%d ", bag->data[i]);
    }
    free(bag);
    return 0;
}