#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* generate_array(int size);
void print_array(int* arr, int size);
void bubble_sort(int* arr, int size);

int main() {
    srand(time(0));
    int* arr = generate_array(SIZE);
    printf("Original array:\n");
    print_array(arr, SIZE);
    bubble_sort(arr, SIZE);
    printf("Sorted array:\n");
    print_array(arr, SIZE);
    free(arr);
    return 0;
}

int* generate_array(int size) {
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

void bubble_sort(int* arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}