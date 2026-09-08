#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int data[SIZE];
    int count;
} DataContainer;

void initializeContainer(DataContainer *container) {
    container->count = 0;
}

void addData(DataContainer *container, int value) {
    if (container->count < SIZE) {
        container->data[container->count++] = value;
    }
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
    srand(time(NULL));
    DataContainer container;
    initializeContainer(&container);

    for (int i = 0; i < 10; i++) {
        addData(&container, rand() % 100);
    }

    printf("Max value: %d\n", findMax(&container));

    return 0;
}