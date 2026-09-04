#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int* merge(int* arr1, int arr1_size, int* arr2, int arr2_size) {
    int* result = (int*)malloc((arr1_size + arr2_size) * sizeof(int));
    int i = 0, j = 0, k = 0;

    while (i < arr1_size && j < arr2_size) {
        if (arr1[i] < arr2[j]) {
            result[k++] = arr1[i++];
        } else {
            result[k++] = arr2[j++];
        }
    }

    while (i < arr1_size) {
        result[k++] = arr1[i++];
    }

    while (j < arr2_size) {
        result[k++] = arr2[j++];
    }

    return result;
}

void printArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int arr1[ARRAY_SIZE], arr2[ARRAY_SIZE];
    int i;

    for (i = 0; i < ARRAY_SIZE; i++) {
        arr1[i] = rand() % 100;
        arr2[i] = rand() % 100;
    }

    printf("Array 1: ");
    printArray(arr1, ARRAY_SIZE);

    printf("Array 2: ");
    printArray(arr2, ARRAY_SIZE);

    int* mergedArray = merge(arr1, ARRAY_SIZE, arr2, ARRAY_SIZE);
    printf("Merged Array: ");
    printArray(mergedArray, ARRAY_SIZE * 2);

    free(mergedArray);
    return 0;
}