#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* createArray(int size) {
    return malloc(size * sizeof(int));
}

void populateArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void printArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int* arr = (int*)createArray(SIZE);
    if (arr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    populateArray(arr, SIZE);
    printf("Original Array: ");
    printArray(arr, SIZE);

    int* reversedArr = (int*)createArray(SIZE);
    if (reversedArr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        free(arr);
        return 1;
    }

    for (int i = 0; i < SIZE; i++) {
        reversedArr[i] = arr[SIZE - 1 - i];
    }

    printf("Reversed Array: ");
    printArray(reversedArr, SIZE);

    free(arr);
    free(reversedArr);

    return 0;
}