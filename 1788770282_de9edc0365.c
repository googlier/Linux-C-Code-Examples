#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void selection_sort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        int min_idx = i;
        for (int j = i+1; j < n; j++)
            if (arr[j] < arr[min_idx])
                min_idx = j;
        swap(&arr[min_idx], &arr[i]);
    }
}

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE];
    for(int i=0; i<ARRAY_SIZE; i++)
        arr[i] = rand() % 100;

    printf("Original array: ");
    for(int i=0; i<ARRAY_SIZE; i++)
        printf("%d ", arr[i]);
    printf("\n");

    selection_sort(arr, ARRAY_SIZE);

    printf("Sorted array: ");
    for(int i=0; i<ARRAY_SIZE; i++)
        printf("%d ", arr[i]);
    printf("\n");

    return 0;
}