#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} DataContainer;

void initializeContainer(DataContainer *container) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        container->data[i] = rand() % 100;
    }
    container->count = ARRAY_SIZE;
}

void displayContainer(DataContainer *container) {
    for (int i = 0; i < container->count; i++) {
        printf("%d ", container->data[i]);
    }
    printf("\n");
}

void bubbleSort(DataContainer *container) {
    int temp;
    for (int i = 0; i < container->count - 1; i++) {
        for (int j = 0; j < container->count - i - 1; j++) {
            if (container->data[j] > container->data[j + 1]) {
                temp = container->data[j];
                container->data[j] = container->data[j + 1];
                container->data[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    DataContainer container;
    initializeContainer(&container);
    printf("Original Data:\n");
    displayContainer(&container);
    bubbleSort(&container);
    printf("Sorted Data:\n");
    displayContainer(&container);
    return 0;
}