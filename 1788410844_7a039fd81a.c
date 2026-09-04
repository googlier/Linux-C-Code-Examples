#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int* array;
    int size;
} ArrayContainer;

ArrayContainer* create_array_container(int size) {
    ArrayContainer* container = (ArrayContainer*)malloc(sizeof(ArrayContainer));
    container->array = (int*)malloc(size * sizeof(int));
    container->size = size;
    return container;
}

void fill_array_with_random(ArrayContainer* container) {
    for (int i = 0; i < container->size; i++) {
        container->array[i] = rand() % 100;
    }
}

void print_array(ArrayContainer* container) {
    for (int i = 0; i < container->size; i++) {
        printf("%d ", container->array[i]);
    }
    printf("\n");
}

void bubble_sort(ArrayContainer* container) {
    for (int i = 0; i < container->size - 1; i++) {
        for (int j = 0; j < container->size - 1 - i; j++) {
            if (container->array[j] > container->array[j + 1]) {
                int temp = container->array[j];
                container->array[j] = container->array[j + 1];
                container->array[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    ArrayContainer* container = create_array_container(ARRAY_SIZE);
    fill_array_with_random(container);
    printf("Unsorted array: ");
    print_array(container);
    bubble_sort(container);
    printf("Sorted array: ");
    print_array(container);
    free(container->array);
    free(container);
    return 0;
}