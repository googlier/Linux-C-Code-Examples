#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 1000;
    }
    printf("Original array: \n");
    print_array(arr, SIZE);
    bubble_sort(arr, SIZE);
    printf("Sorted array: \n");
    print_array(arr, SIZE);
    return 0;
}