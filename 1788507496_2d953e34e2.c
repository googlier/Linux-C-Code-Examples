#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void selection_sort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        int min_idx = i;
        for (int j = i+1; j < n; j++)
            if (arr[j] < arr[min_idx])
                min_idx = j;

        int temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

void print_array(int arr[], int size) {
    for(int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE];
    for(int i = 0; i < ARRAY_SIZE; i++)
        arr[i] = rand() % 1000;

    printf("Original array:\n");
    print_array(arr, ARRAY_SIZE);

    selection_sort(arr, ARRAY_SIZE);

    printf("Sorted array:\n");
    print_array(arr, ARRAY_SIZE);

    return 0;
}