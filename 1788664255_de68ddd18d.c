#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Element;

typedef struct {
    Element *elements;
    int size;
} Collection;

void initialize(Collection *collection, int size) {
    collection->size = size;
    collection->elements = (Element *)malloc(size * sizeof(Element));
}

void addElement(Collection *collection, int value) {
    if (collection->size > 0) {
        collection->elements[--collection->size].value = value;
    }
}

int getElement(Collection *collection, int index) {
    if (index >= 0 && index < SIZE) {
        return collection->elements[index].value;
    }
    return -1;
}

void freeCollection(Collection *collection) {
    free(collection->elements);
}

int main() {
    srand(time(NULL));
    Collection collection;
    initialize(&collection, SIZE);

    for (int i = 0; i < SIZE; i++) {
        addElement(&collection, rand() % 100);
    }

    printf("Element at index 5: %d\n", getElement(&collection, 5));

    freeCollection(&collection);
    return 0;
}