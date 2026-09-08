#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void* allocator(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void free_allocator(void* ptr) {
    free(ptr);
}

int compare(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

void bubble_sort(int* array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int* array = (int*)allocator(SIZE * sizeof(int));
    
    for (int i = 0; i < SIZE; i++) {
        array[i] = rand() % 1000;
    }

    bubble_sort(array, SIZE);

    printf("Sorted array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    free_allocator(array);
    return 0;
}