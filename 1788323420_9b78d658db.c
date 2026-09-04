#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* createArray(int size, int initialValue) {
    int* array = (int*)malloc(size * sizeof(int));
    if (array == NULL) {
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        array[i] = initialValue;
    }
    return array;
}

void* resizeArray(void* array, int oldSize, int newSize, int initialValue) {
    int* newArray = (int*)realloc(array, newSize * sizeof(int));
    if (newArray == NULL) {
        return NULL;
    }
    for (int i = oldSize; i < newSize; i++) {
        newArray[i] = initialValue;
    }
    return newArray;
}

void destroyArray(void* array) {
    free(array);
}

int main() {
    srand(time(NULL));
    int size = rand() % (SIZE + 1);
    int initialValue = rand() % 100;
    void* array = createArray(size, initialValue);
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }
    printf("Array created with size %d and initial value %d\n", size, initialValue);
    size = rand() % (SIZE + 1);
    void* newArray = resizeArray(array, size, size, initialValue);
    if (newArray == NULL) {
        fprintf(stderr, "Memory reallocation failed\n");
        destroyArray(array);
        return 1;
    }
    printf("Array resized to size %d and initial value %d\n", size, initialValue);
    destroyArray(newArray);
    return 0;
}