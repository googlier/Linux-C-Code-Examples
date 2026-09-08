#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Data;

typedef struct {
    Data *data;
    int capacity;
    int size;
} Container;

void initContainer(Container *container, int capacity) {
    container->data = (Data *)malloc(capacity * sizeof(Data));
    container->capacity = capacity;
    container->size = 0;
}

void add(Container *container, int value) {
    if (container->size >= container->capacity) {
        container->capacity *= 2;
        container->data = (Data *)realloc(container->data, container->capacity * sizeof(Data));
    }
    container->data[container->size].value = value;
    container->size++;
}

int get(Container *container, int index) {
    if (index < 0 || index >= container->size) {
        return -1;
    }
    return container->data[index].value;
}

void freeContainer(Container *container) {
    free(container->data);
}

int main() {
    srand(time(0));
    Container container;
    initContainer(&container, 10);

    for (int i = 0; i < 20; i++) {
        add(&container, rand() % 100);
    }

    for (int i = 0; i < 25; i++) {
        int index = rand() % container.size;
        int value = get(&container, index);
        printf("Value at index %d: %d\n", index, value);
    }

    freeContainer(&container);
    return 0;
}