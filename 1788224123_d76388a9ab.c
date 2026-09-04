#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int* merge(int* arr1, int size1, int* arr2, int size2) {
    static int result[ARRAY_SIZE * 2];
    int i = 0, j = 0, k = 0;

    while (i < size1 && j < size2) {
        if (arr1[i] < arr2[j]) {
            result[k++] = arr1[i++];
        } else {
            result[k++] = arr2[j++];
        }
    }

    while (i < size1) {
        result[k++] = arr1[i++];
    }

    while (j < size2) {
        result[k++] = arr2[j++];
    }

    return result;
}

int main() {
    srand(time(0));

    int arr1[ARRAY_SIZE], arr2[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr1[i] = rand() % 100;
        arr2[i] = rand() % 100;
    }

    int* merged = merge(arr1, ARRAY_SIZE, arr2, ARRAY_SIZE);

    printf("Merged array: ");
    for (int i = 0; i < ARRAY_SIZE * 2; i++) {
        printf("%d ", merged[i]);
    }
    printf("\n");

    return 0;
}