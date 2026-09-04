#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* malloc_and_fill(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    for(int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
    return arr;
}

void print_array(int* arr, int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int* arr = (int*)malloc_and_fill(SIZE);
    printf("Original Array: ");
    print_array(arr, SIZE);

    int* sorted_arr = (int*)malloc(SIZE * sizeof(int));
    for(int i = 0; i < SIZE; i++) {
        sorted_arr[i] = arr[i];
    }
    qsort(sorted_arr, SIZE, sizeof(int), (int (*)(const void *, const void *))strcmp);

    printf("Sorted Array: ");
    print_array(sorted_arr, SIZE);

    free(arr);
    free(sorted_arr);

    return 0;
}