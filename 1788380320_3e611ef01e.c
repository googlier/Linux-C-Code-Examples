#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Data;

typedef struct {
    Data *data;
    int size;
} Bag;

Bag *create_bag(int size) {
    Bag *bag = (Bag *)malloc(sizeof(Bag));
    bag->data = (Data *)malloc(size * sizeof(Data));
    bag->size = size;
    return bag;
}

void add_to_bag(Bag *bag, int value) {
    if (bag->size > 0) {
        bag->data[--bag->size].value = value;
    }
}

void shuffle_bag(Bag *bag) {
    srand(time(NULL));
    for (int i = bag->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Data temp = bag->data[i];
        bag->data[i] = bag->data[j];
        bag->data[j] = temp;
    }
}

int get_value_from_bag(Bag *bag) {
    if (bag->size < ARRAY_SIZE) {
        return bag->data[bag->size++].value;
    }
    return -1;
}

void free_bag(Bag *bag) {
    free(bag->data);
    free(bag);
}

int main() {
    Bag *bag = create_bag(ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        add_to_bag(bag, i);
    }
    shuffle_bag(bag);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", get_value_from_bag(bag));
    }
    printf("\n");
    free_bag(bag);
    return 0;
}