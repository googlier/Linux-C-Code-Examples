#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* allocate_memory(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void print_array(int* arr, size_t size) {
    for (size_t i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    size_t size = rand() % 10 + 5;
    int* arr = (int*)allocate_memory(size * sizeof(int));
    
    for (size_t i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original array: ");
    print_array(arr, size);

    for (size_t i = 0; i < size / 2; i++) {
        int temp = arr[i];
        arr[i] = arr[size - 1 - i];
        arr[size - 1 - i] = temp;
    }

    printf("Reversed array: ");
    print_array(arr, size);

    free(arr);
    return 0;
}