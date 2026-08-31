```
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int size;
    int *data;
} Array;

Array* create_array(int size) {
    Array *arr = malloc(sizeof(Array));
    arr->size = size;
    arr->data = malloc(size * sizeof(int));
    return arr;
}

void populate_array(Array *arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void destroy_array(Array *arr) {
    free(arr->data);
    free(arr);
}

int main() {
    Array *arr = create_array(ARRAY_SIZE);
    populate_array(arr);
    printf("Original array: ");
    print_array(arr);

    // Using a simple Bubble Sort for demonstration
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - 1 - i; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j + 1];
                arr->data[j + 1] = temp;
            }
        }
    }

    printf("Sorted array: ");
    print_array(arr);

    destroy_array(arr);
    return 0;
}
```