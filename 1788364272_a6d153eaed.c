#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void fill_array(void* arr, int size, int max_value) {
    int* int_arr = (int*)arr;
    for (int i = 0; i < size; i++) {
        int_arr[i] = rand() % max_value;
    }
}

int* sort_array(void* arr, int size) {
    int* int_arr = (int*)arr;
    qsort(int_arr, size, sizeof(int), (int (*)(const void *, const void *))strcmp);
    return int_arr;
}

void print_array(void* arr, int size) {
    int* int_arr = (int*)arr;
    for (int i = 0; i < size; i++) {
        printf("%d ", int_arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    void* arr = create_array(ARRAY_SIZE);
    fill_array(arr, ARRAY_SIZE, 100);
    int* sorted_arr = sort_array(arr, ARRAY_SIZE);
    print_array(sorted_arr, ARRAY_SIZE);

    free(arr);
    return 0;
}