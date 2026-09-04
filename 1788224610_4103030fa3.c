#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* malloc_and_init(int size) {
    int* ptr = (int*)malloc(size * sizeof(int));
    if (ptr == NULL) {
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        ptr[i] = rand() % 100;
    }
    return ptr;
}

void print_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int* array = (int*)malloc_and_init(SIZE);
    if (array == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    printf("Initial array: ");
    print_array(array, SIZE);

    int* sorted_array = (int*)malloc(SIZE * sizeof(int));
    if (sorted_array == NULL) {
        printf("Memory allocation failed\n");
        free(array);
        return 1;
    }

    for (int i = 0; i < SIZE; i++) {
        sorted_array[i] = array[i];
    }

    for (int i = 0; i < SIZE - 1; i++) {
        for (int j = 0; j < SIZE - i - 1; j++) {
            if (sorted_array[j] > sorted_array[j + 1]) {
                int temp = sorted_array[j];
                sorted_array[j] = sorted_array[j + 1];
                sorted_array[j + 1] = temp;
            }
        }
    }

    printf("Sorted array: ");
    print_array(sorted_array, SIZE);

    free(array);
    free(sorted_array);

    return 0;
}