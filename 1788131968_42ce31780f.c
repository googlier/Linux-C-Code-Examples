```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *elements;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->elements = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array *arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->elements[i] = rand() % 100;
    }
}

void print_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->elements[i]);
    }
    printf("\n");
}

int find_max(Array *arr) {
    int max = arr->elements[0];
    for (int i = 1; i < arr->size; i++) {
        if (arr->elements[i] > max) {
            max = arr->elements[i];
        }
    }
    return max;
}

int main() {
    Array *arr = create_array(ARRAY_SIZE);
    fill_array(arr);
    printf("Array: ");
    print_array(arr);
    int max = find_max(arr);
    printf("Max element: %d\n", max);
    free(arr->elements);
    free(arr);
    return 0;
}
```