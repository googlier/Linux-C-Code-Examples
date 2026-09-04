#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Element;

typedef struct {
    Element *elements;
    int count;
} Container;

Container* create_container() {
    Container *container = malloc(sizeof(Container));
    container->elements = malloc(sizeof(Element) * ARRAY_SIZE);
    container->count = 0;
    return container;
}

void add_element(Container *container, int value) {
    if (container->count < ARRAY_SIZE) {
        container->elements[container->count].value = value;
        container->count++;
    }
}

void shuffle(Container *container) {
    srand(time(NULL));
    for (int i = container->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Element temp = container->elements[i];
        container->elements[i] = container->elements[j];
        container->elements[j] = temp;
    }
}

void print_container(Container *container) {
    for (int i = 0; i < container->count; i++) {
        printf("%d ", container->elements[i].value);
    }
    printf("\n");
}

int main() {
    Container *container = create_container();
    add_element(container, 1);
    add_element(container, 2);
    add_element(container, 3);
    add_element(container, 4);
    add_element(container, 5);
    add_element(container, 6);
    add_element(container, 7);
    add_element(container, 8);
    add_element(container, 9);
    add_element(container, 10);
    shuffle(container);
    print_container(container);
    free(container->elements);
    free(container);
    return 0;
}