#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* create(int size) {
    return malloc(size * sizeof(int));
}

void initialize(int* arr, int size) {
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

void* clone(void* original, int size) {
    int* cloneArr = create(size);
    for (int i = 0; i < size; i++) {
        cloneArr[i] = ((int*)original)[i];
    }
    return cloneArr;
}

int main() {
    srand(time(0));
    int* originalArray = create(SIZE);
    initialize(originalArray, SIZE);
    printf("Original Array: ");
    printArray(originalArray, SIZE);

    int* clonedArray = clone(originalArray, SIZE);
    printf("Cloned Array: ");
    printArray(clonedArray, SIZE);

    free(originalArray);
    free(clonedArray);
    return 0;
}