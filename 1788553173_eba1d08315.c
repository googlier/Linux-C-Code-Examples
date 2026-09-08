#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int size;
    int* array;
} Array;

Array* create_array(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    arr->array = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr->array[i] = rand() % 100;
    }
    return arr;
}

void destroy_array(Array* arr) {
    free(arr->array);
    free(arr);
}

int find_max(Array* arr) {
    int max = arr->array[0];
    for (int i = 1; i < arr->size; i++) {
        if (arr->array[i] > max) {
            max = arr->array[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 1;
    Array* arr = create_array(size);
    printf("Array: ");
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
    int max = find_max(arr);
    printf("Max value: %d\n", max);
    destroy_array(arr);
    return 0;
}