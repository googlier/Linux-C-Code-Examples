#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
} Element;

typedef struct {
    Element *elements;
    int size;
} Collection;

Collection* createCollection() {
    Collection *collection = (Collection*)malloc(sizeof(Collection));
    collection->elements = (Element*)malloc(MAX_NUM * sizeof(Element));
    collection->size = 0;
    return collection;
}

void addElement(Collection *collection, int value) {
    if (collection->size < MAX_NUM) {
        collection->elements[collection->size].value = value;
        collection->size++;
    }
}

int getElement(Collection *collection, int index) {
    if (index >= 0 && index < collection->size) {
        return collection->elements[index].value;
    }
    return -1;
}

void freeCollection(Collection *collection) {
    free(collection->elements);
    free(collection);
}

int main() {
    srand(time(0));

    Collection *collection = createCollection();

    for (int i = 0; i < 10; i++) {
        addElement(collection, rand() % MAX_NUM);
    }

    printf("Collection elements: ");
    for (int i = 0; i < collection->size; i++) {
        printf("%d ", getElement(collection, i));
    }
    printf("\n");

    freeCollection(collection);

    return 0;
}