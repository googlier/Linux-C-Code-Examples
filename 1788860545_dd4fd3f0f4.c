#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Data;

typedef struct {
    Data* data;
    int size;
} Bag;

Bag* create_bag(int size) {
    Bag* bag = (Bag*)malloc(sizeof(Bag));
    bag->data = (Data*)malloc(size * sizeof(Data));
    bag->size = size;
    for (int i = 0; i < size; i++) {
        bag->data[i].value = rand() % 100;
    }
    return bag;
}

void destroy_bag(Bag* bag) {
    free(bag->data);
    free(bag);
}

int bag_contains(Bag* bag, int value) {
    for (int i = 0; i < bag->size; i++) {
        if (bag->data[i].value == value) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    Bag* my_bag = create_bag(10);
    int search_value = rand() % 100;
    if (bag_contains(my_bag, search_value)) {
        printf("Value %d is in the bag\n", search_value);
    } else {
        printf("Value %d is not in the bag\n", search_value);
    }
    destroy_bag(my_bag);
    return 0;
}