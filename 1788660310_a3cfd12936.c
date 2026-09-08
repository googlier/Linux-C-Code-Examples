#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int generate_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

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
    for (i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    srand(time(0));
    int arr[MAX], n;
    n = generate_random_number(5, MAX);
    for (int i = 0; i < n; i++)
        arr[i] = generate_random_number(1, 1000);
    printf("Original array: \n");
    print_array(arr, n);
    insertion_sort(arr, n);
    printf("\nSorted array: \n");
    print_array(arr, n);
    return 0;
}