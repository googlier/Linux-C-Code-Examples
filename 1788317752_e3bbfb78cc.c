#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void fill_array(int arr[], int size, int min, int max) {
    for (int i = 0; i < size; i++) {
        arr[i] = min + rand() % (max - min + 1);
    }
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void bubble_sort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    int arr[ARRAY_SIZE];
    fill_array(arr, ARRAY_SIZE, 1, 1000);
    printf("Original array:\n");
    print_array(arr, ARRAY_SIZE);

    bubble_sort(arr, ARRAY_SIZE);
    printf("Sorted array:\n");
    print_array(arr, ARRAY_SIZE);

    return 0;
}