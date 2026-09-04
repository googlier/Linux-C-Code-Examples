#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
} Container;

typedef struct {
    Container* container;
    int index;
} Iterator;

Iterator* createIterator(Container* container) {
    Iterator* iterator = (Iterator*)malloc(sizeof(Iterator));
    iterator->container = container;
    iterator->index = 0;
    return iterator;
}

int hasNext(Iterator* iterator) {
    return iterator->index < ARRAY_SIZE;
}

int next(Iterator* iterator) {
    return iterator->container->data[iterator->index++];
}

void shuffle(Container* container) {
    srand(time(NULL));
    for (int i = ARRAY_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = container->data[i];
        container->data[i] = container->data[j];
        container->data[j] = temp;
    }
}

int main() {
    Container container;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        container.data[i] = i;
    }

    shuffle(&container);

    Iterator* iterator = createIterator(&container);

    while (hasNext(iterator)) {
        printf("%d ", next(iterator));
    }

    free(iterator);

    return 0;
}