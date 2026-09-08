#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void* allocator(size_t size) {
    void* ptr = malloc(size);
    if (!ptr) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

typedef struct {
    int data[MAX_NUM];
    int count;
} Bag;

Bag* create_bag() {
    Bag* bag = (Bag*)allocator(sizeof(Bag));
    bag->count = 0;
    return bag;
}

void add_to_bag(Bag* bag, int value) {
    if (bag->count < MAX_NUM) {
        bag->data[bag->count++] = value;
    }
}

int* get_random_values(int num_values, int range) {
    int* values = (int*)allocator(num_values * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < num_values; i++) {
        values[i] = rand() % range;
    }
    return values;
}

void free_bag(Bag* bag) {
    free(bag);
}

void free_values(int* values) {
    free(values);
}

int main() {
    Bag* bag = create_bag();
    int num_values = 10;
    int range = 50;
    int* values = get_random_values(num_values, range);

    for (int i = 0; i < num_values; i++) {
        add_to_bag(bag, values[i]);
    }

    printf("Bag contains: ");
    for (int i = 0; i < bag->count; i++) {
        printf("%d ", bag->data[i]);
    }
    printf("\n");

    free_bag(bag);
    free_values(values);
    return 0;
}