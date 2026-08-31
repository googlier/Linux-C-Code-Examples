#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data;
    int (*accept)(void*, int);
} Element;

typedef struct {
    Element* elements;
    int size;
} Container;

void initializeContainer(Container* container, int size) {
    container->elements = (Element*)malloc(size * sizeof(Element));
    container->size = size;
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        container->elements[i].data = rand() % 100;
    }
}

void finalizeContainer(Container* container) {
    free(container->elements);
}

int displayElement(void* element, int index) {
    Element* elem = (Element*)element;
    printf("Element %d: %d\n", index, elem->data);
    return 0;
}

int sumElements(void* element, int index) {
    Element* elem = (Element*)element;
    static int sum = 0;
    sum += elem->data;
    return sum;
}

int main() {
    Container container;
    initializeContainer(&container, ARRAY_SIZE);

    printf("Displaying Elements:\n");
    for (int i = 0; i < container.size; i++) {
        container.elements[i].accept(&container.elements[i], i);
    }

    printf("\nSum of Elements: %d\n", sumElements(&container.elements[0], 0));

    finalizeContainer(&container);
    return 0;
}