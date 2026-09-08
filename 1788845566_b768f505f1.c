#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1])
                swap(&arr[j], &arr[j+1]);
        }
    }
}

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];

    for (int i = 0; i < ARRAY_SIZE; i++)
        arr[i] = rand() % 100;

    printf("Original array: ");
    print_array(arr, ARRAY_SIZE);

    bubble_sort(arr, ARRAY_SIZE);

    printf("Sorted array: ");
    print_array(arr, ARRAY_SIZE);

    return 0;
}