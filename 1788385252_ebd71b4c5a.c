#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *array;
    int size;
} ArrayWrapper;

ArrayWrapper* createArray(int size) {
    ArrayWrapper *wrapper = (ArrayWrapper*)malloc(sizeof(ArrayWrapper));
    wrapper->array = (int*)malloc(size * sizeof(int));
    wrapper->size = size;
    srand(time(0));
    for(int i = 0; i < size; i++) {
        wrapper->array[i] = rand() % 100;
    }
    return wrapper;
}

void freeArray(ArrayWrapper *wrapper) {
    free(wrapper->array);
    free(wrapper);
}

void printArray(ArrayWrapper *wrapper) {
    for(int i = 0; i < wrapper->size; i++) {
        printf("%d ", wrapper->array[i]);
    }
    printf("\n");
}

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

void sortArray(ArrayWrapper *wrapper) {
    qsort(wrapper->array, wrapper->size, sizeof(int), compare);
}

void reverseArray(ArrayWrapper *wrapper) {
    int start = 0;
    int end = wrapper->size - 1;
    while(start < end) {
        int temp = wrapper->array[start];
        wrapper->array[start] = wrapper->array[end];
        wrapper->array[end] = temp;
        start++;
        end--;
    }
}

int main() {
    ArrayWrapper *array = createArray(MAX_SIZE);
    printArray(array);
    sortArray(array);
    printArray(array);
    reverseArray(array);
    printArray(array);
    freeArray(array);
    return 0;
}