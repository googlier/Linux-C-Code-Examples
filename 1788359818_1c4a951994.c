#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* create_random_array(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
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

void selection_sort(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        int min_index = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
        }
        if (min_index != i) {
            int temp = arr[i];
            arr[i] = arr[min_index];
            arr[min_index] = temp;
        }
    }
}

int main() {
    srand(time(0));
    int* arr = create_random_array(SIZE);
    printf("Original Array: ");
    print_array(arr, SIZE);
    selection_sort(arr, SIZE);
    printf("Sorted Array: ");
    print_array(arr, SIZE);
    free(arr);
    return 0;
}