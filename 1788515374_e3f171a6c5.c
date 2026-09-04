#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data;
} Element;

typedef struct {
    Element* elements;
    int size;
} Container;

typedef struct {
    Container* container;
    int index;
} Iterator;

Container* createContainer() {
    Container* container = (Container*)malloc(sizeof(Container));
    container->elements = (Element*)malloc(ARRAY_SIZE * sizeof(Element));
    container->size = 0;
    return container;
}

void addElement(Container* container, int data) {
    if (container->size < ARRAY_SIZE) {
        container->elements[container->size].data = data;
        container->size++;
    }
}

Iterator* createIterator(Container* container) {
    Iterator* iterator = (Iterator*)malloc(sizeof(Iterator));
    iterator->container = container;
    iterator->index = 0;
    return iterator;
}

int hasNext(Iterator* iterator) {
    return iterator->index < iterator->container->size;
}

int next(Iterator* iterator) {
    return iterator->container->elements[iterator->index++].data;
}

void destroyContainer(Container* container) {
    free(container->elements);
    free(container);
}

void destroyIterator(Iterator* iterator) {
    free(iterator);
}

int main() {
    srand(time(NULL));
    Container* container = createContainer();
    Iterator* iterator = createIterator(container);

    for (int i = 0; i < 20; i++) {
        addElement(container, rand() % 100);
    }

    printf("Elements in the container: ");
    while (hasNext(iterator)) {
        printf("%d ", next(iterator));
    }
    printf("\n");

    destroyIterator(iterator);
    destroyContainer(container);

    return 0;
}