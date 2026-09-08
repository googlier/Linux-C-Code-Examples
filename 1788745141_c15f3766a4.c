#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void selection_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_index = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
        }
        swap(&arr[min_index], &arr[i]);
    }
}

void display_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int arr[MAX];
    int n = rand() % 20 + 5;

    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original Array: \n");
    display_array(arr, n);

    selection_sort(arr, n);

    printf("Sorted Array: \n");
    display_array(arr, n);

    return 0;
}