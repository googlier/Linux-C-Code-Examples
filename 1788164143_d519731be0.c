#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

typedef struct {
    Array* array;
    int size;
} Container;

Container* create_container(int size) {
    Container* container = (Container*)malloc(sizeof(Container));
    container->array = (Array*)malloc(sizeof(Array));
    container->size = size;
    for (int i = 0; i < size; i++) {
        container->array->data[i] = rand() % 100;
    }
    return container;
}

void destroy_container(Container* container) {
    free(container->array);
    free(container);
}

void print_array(int* data, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Container* container = create_container(SIZE);
    printf("Original array: ");
    print_array(container->array->data, container->size);

    // Shuffle the array using Fisher-Yates shuffle algorithm
    for (int i = container->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = container->array->data[i];
        container->array->data[i] = container->array->data[j];
        container->array->data[j] = temp;
    }

    printf("Shuffled array: ");
    print_array(container->array->data, container->size);

    destroy_container(container);
    return 0;
}