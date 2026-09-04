#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int *data;
    int size;
} Array;

typedef struct {
    Array *array;
} Randomizer;

void init_array(Array *array, int size) {
    array->data = (int *)malloc(size * sizeof(int));
    array->size = size;
    for (int i = 0; i < size; i++) {
        array->data[i] = i;
    }
}

void shuffle_array(Array *array) {
    srand(time(NULL));
    for (int i = array->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array->data[i];
        array->data[i] = array->data[j];
        array->data[j] = temp;
    }
}

void print_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

Randomizer* create_randomizer(int size) {
    Randomizer *randomizer = (Randomizer *)malloc(sizeof(Randomizer));
    randomizer->array = (Array *)malloc(sizeof(Array));
    init_array(randomizer->array, size);
    shuffle_array(randomizer->array);
    return randomizer;
}

void destroy_randomizer(Randomizer *randomizer) {
    free(randomizer->array->data);
    free(randomizer->array);
    free(randomizer);
}

int main() {
    Randomizer *randomizer = create_randomizer(ARRAY_SIZE);
    print_array(randomizer->array);
    destroy_randomizer(randomizer);
    return 0;
}