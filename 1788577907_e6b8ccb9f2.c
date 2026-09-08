#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Bag;

void init_bag(Bag *bag) {
    bag->count = 0;
}

void add_to_bag(Bag *bag, int value) {
    if (bag->count < ARRAY_SIZE) {
        bag->data[bag->count++] = value;
    }
}

int get_random_value(Bag *bag) {
    if (bag->count == 0) {
        return -1;
    }
    int index = rand() % bag->count;
    return bag->data[index];
}

int main() {
    srand(time(NULL));
    Bag my_bag;
    init_bag(&my_bag);
    add_to_bag(&my_bag, 10);
    add_to_bag(&my_bag, 20);
    add_to_bag(&my_bag, 30);
    printf("Random value from bag: %d\n", get_random_value(&my_bag));
    return 0;
}