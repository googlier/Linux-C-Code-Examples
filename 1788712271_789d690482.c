#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int* generate_random_array(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX;
    }
    return arr;
}

void selection_sort(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        int min_index = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
        }
        int temp = arr[min_index];
        arr[min_index] = arr[i];
        arr[i] = temp;
    }
}

void print_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int size = 10;
    int* arr = generate_random_array(size);
    printf("Original array: ");
    print_array(arr, size);
    selection_sort(arr, size);
    printf("Sorted array: ");
    print_array(arr, size);
    free(arr);
    return 0;
}