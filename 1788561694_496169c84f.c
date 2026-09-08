#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int* array;
    int size;
} Array;

void fill_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        arr->array[i] = rand() % 100;
    }
}

void print_array(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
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
    Array arr;
    arr.size = ARRAY_SIZE;
    arr.array = (int*)malloc(arr.size * sizeof(int));
    
    fill_array(&arr);
    printf("Array: ");
    print_array(&arr);
    
    int max = find_max(&arr);
    printf("Max value: %d\n", max);
    
    free(arr.array);
    return 0;
}