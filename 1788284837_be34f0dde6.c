#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* createArray(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    if (arr == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
    return arr;
}

void printArray(void* arr, int size) {
    int* intArr = (int*)arr;
    for (int i = 0; i < size; i++) {
        printf("%d ", intArr[i]);
    }
    printf("\n");
}

void* sortArray(void* arr, int size) {
    int* intArr = (int*)arr;
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (intArr[j] > intArr[j + 1]) {
                int temp = intArr[j];
                intArr[j] = intArr[j + 1];
                intArr[j + 1] = temp;
            }
        }
    }
    return arr;
}

int main() {
    srand(time(NULL));

    void* arr = createArray(SIZE);
    printf("Original Array: ");
    printArray(arr, SIZE);

    arr = sortArray(arr, SIZE);
    printf("Sorted Array: ");
    printArray(arr, SIZE);

    free(arr);
    return 0;
}