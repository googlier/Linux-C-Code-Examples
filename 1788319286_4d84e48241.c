#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* (*strategy)(int*, int);

int bubble_sort(int* arr, int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
    return arr;
}

int selection_sort(int* arr, int n) {
    for (int i = 0; i < n-1; i++) {
        int min_idx = i;
        for (int j = i+1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        int temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
    return arr;
}

void print_array(int* arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }
    printf("Original array: ");
    print_array(arr, SIZE);

    int choice = rand() % 2;
    if (choice == 0) {
        strategy = bubble_sort;
        printf("Using Bubble Sort\n");
    } else {
        strategy = selection_sort;
        printf("Using Selection Sort\n");
    }

    int* sorted_arr = (int*)strategy(arr, SIZE);
    printf("Sorted array: ");
    print_array(sorted_arr, SIZE);

    return 0;
}