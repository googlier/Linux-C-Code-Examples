#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* merge(int* arr1, int size1, int* arr2, int size2) {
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
    srand(time(NULL));
    int* arr1 = (int*)malloc(SIZE * sizeof(int));
    int* arr2 = (int*)malloc(SIZE * sizeof(int));
    for (int i = 0; i < SIZE; i++) {
        arr1[i] = rand() % 100;
        arr2[i] = rand() % 100;
    }
    int* merged = merge(arr1, SIZE, arr2, SIZE);
    for (int i = 0; i < SIZE * 2; i++) {
        printf("%d ", merged[i]);
    }
    printf("\n");
    free(arr1);
    free(arr2);
    free(merged);
    return 0;
}