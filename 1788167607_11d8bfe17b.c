#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int *array;
    int size;
} Array;

Array* create_array(int size) {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->array = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fill_array(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % MAX_NUM;
    }
}

int find_max(Array *arr) {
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
    Array *arr = create_array(size);
    fill_array(arr);
    int max = find_max(arr);
    printf("Array size: %d\n", arr->size);
    printf("Array elements: ");
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
    printf("Maximum value: %d\n", max);
    free(arr->array);
    free(arr);
    return 0;
}