#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int generate_random_number(int range) {
    return rand() % range;
}

void* allocate_memory(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

void deallocate_memory(void* ptr) {
    free(ptr);
}

void print_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bubble_sort(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    int size = generate_random_number(MAX);
    int* arr = (int*)allocate_memory(size * sizeof(int));

    for (int i = 0; i < size; i++) {
        arr[i] = generate_random_number(MAX);
    }

    bubble_sort(arr, size);

    print_array(arr, size);

    deallocate_memory(arr);

    return 0;
}