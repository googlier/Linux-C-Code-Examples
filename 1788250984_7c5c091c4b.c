#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} DataContainer;

void initializeContainer(DataContainer *container) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        container->data[i] = rand() % 100;
    }
    container->count = ARRAY_SIZE;
}

int findMax(DataContainer *container) {
    int max = container->data[0];
    for (int i = 1; i < container->count; i++) {
        if (container->data[i] > max) {
            max = container->data[i];
        }
    }
    return max;
}

int main() {
    srand(time(0));
    DataContainer container;
    initializeContainer(&container);
    int max = findMax(&container);
    printf("Max value: %d\n", max);
    return 0;
}