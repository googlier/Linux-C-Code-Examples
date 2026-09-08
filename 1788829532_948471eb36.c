#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} DataContainer;

void init_container(DataContainer *container) {
    container->count = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        container->data[i] = rand() % 100;
    }
}

void bubble_sort(DataContainer *container) {
    int temp;
    for (int i = 0; i < container->count - 1; i++) {
        for (int j = 0; j < container->count - 1 - i; j++) {
            if (container->data[j] > container->data[j + 1]) {
                temp = container->data[j];
                container->data[j] = container->data[j + 1];
                container->data[j + 1] = temp;
            }
        }
    }
}

void print_container(DataContainer *container) {
    for (int i = 0; i < container->count; i++) {
        printf("%d ", container->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    DataContainer container;
    init_container(&container);
    printf("Unsorted array:\n");
    print_container(&container);
    bubble_sort(&container);
    printf("Sorted array:\n");
    print_container(&container);
    return 0;
}