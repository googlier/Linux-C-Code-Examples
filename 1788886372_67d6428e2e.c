#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* createArray(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    if (array == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    return array;
}

void fillArray(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void printArray(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    void* arr = createArray(SIZE);
    fillArray(arr, SIZE);
    printArray(arr, SIZE);

    free(arr);
    return 0;
}