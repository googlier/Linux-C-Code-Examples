#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} DataContainer;

typedef struct {
    DataContainer *container;
    int index;
} Iterator;

void initializeContainer(DataContainer *container) {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        container->data[i] = rand() % 100;
    }
}

int getNext(Iterator *iterator) {
    if (iterator->index >= ARRAY_SIZE) {
        return -1;
    }
    return iterator->container->data[iterator->index++];
}

int main() {
    DataContainer container;
    Iterator iterator = {&container, 0};

    initializeContainer(&container);

    int value;
    while ((value = getNext(&iterator)) != -1) {
        printf("%d ", value);
    }

    return 0;
}