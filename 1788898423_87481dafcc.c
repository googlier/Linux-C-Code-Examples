#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void fillArray(int arr[], int size) {
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int* mergeArrays(int arr1[], int size1, int arr2[], int size2) {
    int* merged = (int*)malloc((size1 + size2) * sizeof(int));
    int i = 0, j = 0, k = 0;
    while (i < size1 && j < size2) {
        if (arr1[i] < arr2[j]) {
            merged[k++] = arr1[i++];
        } else {
            merged[k++] = arr2[j++];
        }
    }
    while (i < size1) {
        merged[k++] = arr1[i++];
    }
    while (j < size2) {
        merged[k++] = arr2[j++];
    }
    return merged;
}

int main() {
    int arr1[SIZE], arr2[SIZE];
    fillArray(arr1, SIZE);
    fillArray(arr2, SIZE);
    printArray(arr1, SIZE);
    printArray(arr2, SIZE);
    int* merged = mergeArrays(arr1, SIZE, arr2, SIZE);
    printf("Merged Array: ");
    printArray(merged, SIZE * 2);
    free(merged);
    return 0;
}