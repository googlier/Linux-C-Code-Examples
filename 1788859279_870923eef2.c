#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* createArray(int size) {
    return malloc(size * sizeof(int));
}

void fillArray(void* array, int size, int max) {
    int* arr = (int*)array;
    srand(time(0));
    for(int i = 0; i < size; i++) {
        arr[i] = rand() % max;
    }
}

void printArray(void* array, int size) {
    int* arr = (int*)array;
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void* merge(void* a, int size1, void* b, int size2) {
    int* result = (int*)createArray(size1 + size2);
    int i = 0, j = 0, k = 0;
    int* arr1 = (int*)a;
    int* arr2 = (int*)b;
    while(i < size1 && j < size2) {
        if(arr1[i] < arr2[j]) {
            result[k++] = arr1[i++];
        } else {
            result[k++] = arr2[j++];
        }
    }
    while(i < size1) {
        result[k++] = arr1[i++];
    }
    while(j < size2) {
        result[k++] = arr2[j++];
    }
    return result;
}

int main() {
    int size1 = 5, size2 = 5;
    void* array1 = createArray(size1);
    void* array2 = createArray(size2);
    fillArray(array1, size1, MAX);
    fillArray(array2, size2, MAX);
    printArray(array1, size1);
    printArray(array2, size2);
    void* mergedArray = merge(array1, size1, array2, size2);
    printArray(mergedArray, size1 + size2);
    free(array1);
    free(array2);
    free(mergedArray);
    return 0;
}