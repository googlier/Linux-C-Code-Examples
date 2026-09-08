#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Box;

typedef struct {
    Box* boxes;
    int size;
} Container;

void swap(Box* a, Box* b) {
    Box temp = *a;
    *a = *b;
    *b = temp;
}

Container* createContainer(int size) {
    Container* container = (Container*)malloc(sizeof(Container));
    container->boxes = (Box*)malloc(size * sizeof(Box));
    container->size = size;
    return container;
}

void fillContainer(Container* container) {
    srand(time(NULL));
    for (int i = 0; i < container->size; i++) {
        container->boxes[i].value = rand() % 100;
    }
}

void sortContainer(Container* container) {
    for (int i = 0; i < container->size - 1; i++) {
        for (int j = 0; j < container->size - i - 1; j++) {
            if (container->boxes[j].value > container->boxes[j + 1].value) {
                swap(&container->boxes[j], &container->boxes[j + 1]);
            }
        }
    }
}

void printContainer(Container* container) {
    for (int i = 0; i < container->size; i++) {
        printf("%d ", container->boxes[i].value);
    }
    printf("\n");
}

int main() {
    Container* container = createContainer(SIZE);
    fillContainer(container);
    printf("Unsorted:\n");
    printContainer(container);
    sortContainer(container);
    printf("Sorted:\n");
    printContainer(container);
    free(container->boxes);
    free(container);
    return 0;
}