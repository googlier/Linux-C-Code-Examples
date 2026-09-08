#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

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
    int size = rand() % 10 + 5;
    int arr[MAX_NUM];

    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original array: ");
    print_array(arr, size);

    bubble_sort(arr, size);

    printf("Sorted array: ");
    print_array(arr, size);

    return 0;
}