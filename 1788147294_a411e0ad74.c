#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} ArrayContainer;

void initialize_array(ArrayContainer *container) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        container->data[i] = rand() % 100;
    }
}

int find_max(ArrayContainer *container) {
    int max = container->data[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (container->data[i] > max) {
            max = container->data[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    ArrayContainer container;
    initialize_array(&container);
    int max_value = find_max(&container);
    printf("Max value in array: %d\n", max_value);
    return 0;
}