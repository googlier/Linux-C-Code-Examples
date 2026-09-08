#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Element;

typedef struct {
    Element *elements;
    int size;
} Collection;

void initializeCollection(Collection *collection) {
    collection->elements = (Element *)malloc(ARRAY_SIZE * sizeof(Element));
    collection->size = 0;
}

void addElement(Collection *collection, int value) {
    if (collection->size < ARRAY_SIZE) {
        collection->elements[collection->size].value = value;
        collection->size++;
    } else {
        printf("Collection is full\n");
    }
}

int getElement(Collection *collection, int index) {
    if (index >= 0 && index < collection->size) {
        return collection->elements[index].value;
    } else {
        printf("Index out of bounds\n");
        return -1;
    }
}

void destroyCollection(Collection *collection) {
    free(collection->elements);
}

int main() {
    srand(time(0));

    Collection collection;
    initializeCollection(&collection);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        addElement(&collection, rand() % 100);
    }

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("Element %d: %d\n", i, getElement(&collection, i));
    }

    destroyCollection(&collection);

    return 0;
}