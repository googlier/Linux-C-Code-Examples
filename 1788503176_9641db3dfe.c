#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* CreateArray(int size) {
    return malloc(size * sizeof(int));
}

void DeleteArray(void* array) {
    free(array);
}

void FillArray(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void PrintArray(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void* CopyArray(void* src, int size) {
    int* dest = CreateArray(size);
    int* srcArr = (int*)src;
    for (int i = 0; i < size; i++) {
        dest[i] = srcArr[i];
    }
    return dest;
}

int main() {
    srand(time(NULL));
    int* arr = CreateArray(SIZE);
    FillArray(arr, SIZE);
    PrintArray(arr, SIZE);

    int* arrCopy = CopyArray(arr, SIZE);
    PrintArray(arrCopy, SIZE);

    DeleteArray(arr);
    DeleteArray(arrCopy);

    return 0;
}