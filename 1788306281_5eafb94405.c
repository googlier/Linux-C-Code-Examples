#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int* generate_array(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX;
    }
    return arr;
}

int* sort_array(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    return arr;
}

void print_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int size = 10;
    int* arr = generate_array(size);
    printf("Original array: ");
    print_array(arr, size);
    int* sorted_arr = sort_array(arr, size);
    printf("Sorted array: ");
    print_array(sorted_arr, size);
    free(arr);
    free(sorted_arr);
    return 0;
}