#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
} Box;

typedef struct {
    Box* boxes;
    int size;
} BoxContainer;

void initializeBoxContainer(BoxContainer* container, int size) {
    container->boxes = (Box*)malloc(size * sizeof(Box));
    container->size = size;
}

void fillBoxContainer(BoxContainer* container) {
    for (int i = 0; i < container->size; i++) {
        container->boxes[i].data = rand() % 100;
    }
}

void sortBoxContainer(BoxContainer* container) {
    for (int i = 0; i < container->size - 1; i++) {
        for (int j = 0; j < container->size - i - 1; j++) {
            if (container->boxes[j].data > container->boxes[j + 1].data) {
                Box temp = container->boxes[j];
                container->boxes[j] = container->boxes[j + 1];
                container->boxes[j + 1] = temp;
            }
        }
    }
}

void printBoxContainer(BoxContainer* container) {
    for (int i = 0; i < container->size; i++) {
        printf("%d ", container->boxes[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    BoxContainer container;
    initializeBoxContainer(&container, SIZE);
    fillBoxContainer(&container);
    printf("Before sorting: ");
    printBoxContainer(&container);
    sortBoxContainer(&container);
    printf("After sorting: ");
    printBoxContainer(&container);
    free(container.boxes);
    return 0;
}