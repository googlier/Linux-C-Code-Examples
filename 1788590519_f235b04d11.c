#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Container;

Container* createContainer(int size) {
    Container* container = (Container*)malloc(sizeof(Container));
    container->size = size;
    for (int i = 0; i < size; i++) {
        container->data[i] = rand() % 100;
    }
    return container;
}

void printContainer(Container* container) {
    for (int i = 0; i < container->size; i++) {
        printf("%d ", container->data[i]);
    }
    printf("\n");
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Container* container) {
    for (int i = 0; i < container->size - 1; i++) {
        for (int j = 0; j < container->size - i - 1; j++) {
            if (container->data[j] > container->data[j + 1]) {
                swap(&container->data[j], &container->data[j + 1]);
            }
        }
    }
}

int main() {
    srand(time(0));
    Container* container = createContainer(ARRAY_SIZE);
    printf("Original Array:\n");
    printContainer(container);
    bubbleSort(container);
    printf("Sorted Array:\n");
    printContainer(container);
    free(container);
    return 0;
}