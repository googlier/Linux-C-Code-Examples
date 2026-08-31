#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 10

void* createArray(int size, size_t typeSize) {
    return malloc(size * typeSize);
}

void freeArray(void* array) {
    free(array);
}

void fillArray(void* array, int size, size_t typeSize, int value) {
    int* intArray = (int*)array;
    for (int i = 0; i < size; i++) {
        intArray[i] = value;
    }
}

void printArray(void* array, int size, size_t typeSize) {
    int* intArray = (int*)array;
    for (int i = 0; i < size; i++) {
        printf("%d ", intArray[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int size = SIZE;
    int* array = (int*)createArray(size, sizeof(int));
    fillArray(array, size, sizeof(int), rand() % 100);
    printArray(array, size, sizeof(int));

    freeArray(array);

    return 0;
}