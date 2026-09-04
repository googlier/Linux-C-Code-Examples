#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* my_malloc(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        printf("Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void my_free(void* ptr) {
    free(ptr);
}

int* generate_random_array(int size) {
    int* arr = (int*)my_malloc(size * sizeof(int));
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
    return arr;
}

void print_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int* bubble_sort(int* arr, int size) {
    int temp;
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    return arr;
}

int main() {
    int* arr = generate_random_array(SIZE);
    printf("Original array: ");
    print_array(arr, SIZE);

    arr = bubble_sort(arr, SIZE);
    printf("Sorted array: ");
    print_array(arr, SIZE);

    my_free(arr);
    return 0;
}