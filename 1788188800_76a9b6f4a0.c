#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
} Data;

typedef struct {
    Data* data;
    int size;
} DataContainer;

void initializeContainer(DataContainer* container, int size) {
    container->data = (Data*)malloc(size * sizeof(Data));
    container->size = size;
}

void populateContainer(DataContainer* container) {
    srand(time(NULL));
    for (int i = 0; i < container->size; i++) {
        container->data[i].value = rand() % (MAX_NUM + 1);
    }
}

void printContainer(DataContainer* container) {
    for (int i = 0; i < container->size; i++) {
        printf("%d ", container->data[i].value);
    }
    printf("\n");
}

void freeContainer(DataContainer* container) {
    free(container->data);
}

void bubbleSort(DataContainer* container) {
    int temp;
    for (int i = 0; i < container->size - 1; i++) {
        for (int j = 0; j < container->size - 1 - i; j++) {
            if (container->data[j].value > container->data[j + 1].value) {
                temp = container->data[j].value;
                container->data[j].value = container->data[j + 1].value;
                container->data[j + 1].value = temp;
            }
        }
    }
}

int main() {
    DataContainer container;
    initializeContainer(&container, 10);
    populateContainer(&container);
    printf("Original Container: ");
    printContainer(&container);
    bubbleSort(&container);
    printf("Sorted Container: ");
    printContainer(&container);
    freeContainer(&container);
    return 0;
}