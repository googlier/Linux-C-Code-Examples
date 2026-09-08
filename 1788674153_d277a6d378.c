#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int* selectionSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        int min_idx = i;
        for (int j = i+1; j < n; j++)
            if (arr[j] < arr[min_idx])
                min_idx = j;

        int temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
    return arr;
}

int* generateRandomArray(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    srand(time(0));
    for (int i = 0; i < size; i++)
        arr[i] = rand() % 1000;
    return arr;
}

int main() {
    int* arr = generateRandomArray(ARRAY_SIZE);
    arr = selectionSort(arr, ARRAY_SIZE);

    printf("Sorted array: \n");
    for (int i = 0; i < ARRAY_SIZE; i++)
        printf("%d ", arr[i]);

    free(arr);
    return 0;
}