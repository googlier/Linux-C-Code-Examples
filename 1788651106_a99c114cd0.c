#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void fill_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void insertion_sort(int arr[], int size) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

int main() {
    srand(time(NULL));
    int arr[SIZE];
    fill_array(arr, SIZE);
    printf("Original array: ");
    print_array(arr, SIZE);
    insertion_sort(arr, SIZE);
    printf("Sorted array: ");
    print_array(arr, SIZE);
    return 0;
}