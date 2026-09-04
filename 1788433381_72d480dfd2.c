#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int value;
} Data;

typedef struct {
    Data* data;
    int size;
    int capacity;
} Container;

void init(Container* container, int capacity) {
    container->data = (Data*)malloc(capacity * sizeof(Data));
    container->size = 0;
    container->capacity = capacity;
}

void push(Container* container, int value) {
    if (container->size == container->capacity) {
        container->capacity *= 2;
        container->data = (Data*)realloc(container->data, container->capacity * sizeof(Data));
    }
    container->data[container->size].value = value;
    container->size++;
}

int pop(Container* container) {
    if (container->size == 0) {
        fprintf(stderr, "Container is empty\n");
        exit(1);
    }
    int value = container->data[container->size - 1].value;
    container->size--;
    return value;
}

void printContainer(Container* container) {
    for (int i = 0; i < container->size; i++) {
        printf("%d ", container->data[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Container container;
    init(&container, 5);

    for (int i = 0; i < MAX; i++) {
        push(&container, rand() % 100);
    }

    printContainer(&container);

    while (container.size > 0) {
        printf("Popped: %d\n", pop(&container));
    }

    free(container.data);
    return 0;
}