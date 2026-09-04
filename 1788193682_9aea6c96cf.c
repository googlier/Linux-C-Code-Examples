#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Box;

typedef struct {
    Box *boxes;
    int size;
} Container;

void initialize(Container *container, int size) {
    container->size = size;
    container->boxes = (Box*)malloc(container->size * sizeof(Box));
    srand(time(0));
    for (int i = 0; i < container->size; i++) {
        container->boxes[i].value = rand() % 100;
    }
}

void swap(Box *a, Box *b) {
    Box temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Container *container) {
    for (int i = 0; i < container->size - 1; i++) {
        for (int j = 0; j < container->size - i - 1; j++) {
            if (container->boxes[j].value > container->boxes[j + 1].value) {
                swap(&container->boxes[j], &container->boxes[j + 1]);
            }
        }
    }
}

void printContainer(Container *container) {
    for (int i = 0; i < container->size; i++) {
        printf("%d ", container->boxes[i].value);
    }
    printf("\n");
}

int main() {
    Container container;
    initialize(&container, 10);
    printf("Unsorted container:\n");
    printContainer(&container);
    bubbleSort(&container);
    printf("Sorted container:\n");
    printContainer(&container);
    free(container.boxes);
    return 0;
}