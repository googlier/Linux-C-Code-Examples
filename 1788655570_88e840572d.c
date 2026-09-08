#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void insertion_sort(int arr[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void print_array(int arr[], int size) {
    int i;
    for (i=0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    srand(time(0));
    int arr[MAX_SIZE], n = 10;
    for (int i = 0; i < n; i++)
        arr[i] = rand() % 100;

    printf("Unsorted array: \n");
    print_array(arr, n);

    insertion_sort(arr, n);

    printf("Sorted array: \n");
    print_array(arr, n);

    return 0;
}