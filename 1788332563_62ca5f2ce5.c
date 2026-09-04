#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Box;

typedef struct {
    Box *boxes;
    int count;
} Container;

void initializeContainer(Container *container, int size) {
    container->boxes = (Box *)malloc(size * sizeof(Box));
    container->count = size;
}

void populateContainer(Container *container, int min, int max) {
    srand(time(NULL));
    for (int i = 0; i < container->count; i++) {
        container->boxes[i].value = rand() % (max - min + 1) + min;
    }
}

void printContainer(Container *container) {
    for (int i = 0; i < container->count; i++) {
        printf("%d ", container->boxes[i].value);
    }
    printf("\n");
}

int main() {
    Container container;
    initializeContainer(&container, 10);
    populateContainer(&container, 1, 100);
    printContainer(&container);
    free(container.boxes);
    return 0;
}