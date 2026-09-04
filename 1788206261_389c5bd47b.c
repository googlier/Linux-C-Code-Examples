#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int* create_array(int size) {
    return (int*)malloc(size * sizeof(int));
}

void fill_array(int* arr, int size, int min, int max) {
    for (int i = 0; i < size; i++) {
        arr[i] = min + rand() % (max - min + 1);
    }
}

void print_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void quick_sort(int* arr, int left, int right) {
    if (left < right) {
        int pivot = arr[right];
        int i = (left - 1);
        for (int j = left; j <= right - 1; j++) {
            if (arr[j] < pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        int temp = arr[i + 1];
        arr[i + 1] = arr[right];
        arr[right] = temp;
        int pi = i + 1;
        quick_sort(arr, left, pi - 1);
        quick_sort(arr, pi + 1, right);
    }
}

int main() {
    srand(time(0));
    int size = 10;
    int* arr = create_array(size);
    fill_array(arr, size, 1, 100);
    printf("Original array: ");
    print_array(arr, size);
    quick_sort(arr, 0, size - 1);
    printf("Sorted array: ");
    print_array(arr, size);
    free(arr);
    return 0;
}