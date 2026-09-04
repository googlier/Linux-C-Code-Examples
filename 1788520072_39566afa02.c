#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Box;

typedef struct {
    Box* boxes;
    int size;
} Container;

typedef struct {
    Container* container;
    int index;
} Iterator;

Iterator* createIterator(Container* container) {
    Iterator* iterator = malloc(sizeof(Iterator));
    iterator->container = container;
    iterator->index = 0;
    return iterator;
}

int hasNext(Iterator* iterator) {
    return iterator->index < iterator->container->size;
}

Box* next(Iterator* iterator) {
    if (hasNext(iterator)) {
        Box* box = &iterator->container->boxes[iterator->index];
        iterator->index++;
        return box;
    }
    return NULL;
}

void addBox(Container* container, int value) {
    container->boxes = realloc(container->boxes, (container->size + 1) * sizeof(Box));
    container->boxes[container->size].value = value;
    container->size++;
}

void reverseContainer(Container* container) {
    for (int i = 0; i < container->size / 2; i++) {
        Box temp = container->boxes[i];
        container->boxes[i] = container->boxes[container->size - i - 1];
        container->boxes[container->size - i - 1] = temp;
    }
}

int main() {
    srand(time(NULL));

    Container* container = malloc(sizeof(Container));
    container->boxes = NULL;
    container->size = 0;

    for (int i = 0; i < 10; i++) {
        addBox(container, rand() % 100);
    }

    Iterator* iterator = createIterator(container);

    printf("Original container:\n");
    while (Box* box = next(iterator)) {
        printf("%d ", box->value);
    }
    printf("\n");

    reverseContainer(container);

    iterator->index = 0;

    printf("Reversed container:\n");
    while (Box* box = next(iterator)) {
        printf("%d ", box->value);
    }
    printf("\n");

    free(iterator->container->boxes);
    free(iterator->container);
    free(iterator);

    return 0;
}