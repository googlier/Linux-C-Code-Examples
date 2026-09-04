#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int* bubble_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    return arr;
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int size = rand() % 10 + 5;
    int* arr = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
    printf("Original array: ");
    print_array(arr, size);
    int* sorted_arr = bubble_sort(arr, size);
    printf("Sorted array: ");
    print_array(sorted_arr, size);
    free(arr);
    return 0;
}