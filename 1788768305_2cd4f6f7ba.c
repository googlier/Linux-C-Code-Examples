#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Container;

void initializeContainer(Container *container) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        container->data[i] = rand() % 100;
    }
    container->count = ARRAY_SIZE;
}

void printContainer(Container *container) {
    for (int i = 0; i < container->count; i++) {
        printf("%d ", container->data[i]);
    }
    printf("\n");
}

void selectionSort(Container *container) {
    for (int i = 0; i < container->count - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < container->count; j++) {
            if (container->data[j] < container->data[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            int temp = container->data[i];
            container->data[i] = container->data[minIndex];
            container->data[minIndex] = temp;
        }
    }
}

int main() {
    srand(time(0));
    Container container;
    initializeContainer(&container);
    printf("Original array: ");
    printContainer(&container);
    selectionSort(&container);
    printf("Sorted array: ");
    printContainer(&container);
    return 0;
}