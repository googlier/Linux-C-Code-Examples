```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int* merge(int* arr1, int size1, int* arr2, int size2) {
    int* result = (int*)malloc((size1 + size2) * sizeof(int));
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

int* generateRandomArray(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000;
    }
    return arr;
}

int main() {
    srand(time(0));

    int size1 = rand() % MAX_SIZE + 1;
    int size2 = rand() % MAX_SIZE + 1;

    int* arr1 = generateRandomArray(size1);
    int* arr2 = generateRandomArray(size2);

    printf("Array 1: ");
    for (int i = 0; i < size1; i++) {
        printf("%d ", arr1[i]);
    }
    printf("\n");

    printf("Array 2: ");
    for (int i = 0; i < size2; i++) {
        printf("%d ", arr2[i]);
    }
    printf("\n");

    int* mergedArray = merge(arr1, size1, arr2, size2);

    printf("Merged Array: ");
    for (int i = 0; i < size1 + size2; i++) {
        printf("%d ", mergedArray[i]);
    }
    printf("\n");

    free(arr1);
    free(arr2);
    free(mergedArray);

    return 0;
}
```