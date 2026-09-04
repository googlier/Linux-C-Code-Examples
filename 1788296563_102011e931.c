#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int* generate_random_array(int size);
void swap(int* a, int* b);
void quick_sort(int* arr, int low, int high);
void print_array(int* arr, int size);

int main() {
    srand(time(NULL));
    int size = rand() % MAX_NUM + 1;
    int* arr = generate_random_array(size);

    printf("Original array: ");
    print_array(arr, size);

    quick_sort(arr, 0, size - 1);

    printf("Sorted array: ");
    print_array(arr, size);

    free(arr);
    return 0;
}

int* generate_random_array(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % MAX_NUM;
    }
    return arr;
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void quick_sort(int* arr, int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = low - 1;

        for (int j = low; j < high; j++) {
            if (arr[j] < pivot) {
                i++;
                swap(&arr[i], &arr[j]);
            }
        }
        swap(&arr[i + 1], &arr[high]);
        int pi = i + 1;

        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

void print_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}