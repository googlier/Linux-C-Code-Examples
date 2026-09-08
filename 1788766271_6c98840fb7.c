#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createArray() {
    DynamicArray *arr = (DynamicArray*)malloc(sizeof(DynamicArray));
    arr->data = (int*)malloc(MAX_SIZE * sizeof(int));
    arr->size = 0;
    return arr;
}

void addElement(DynamicArray *arr, int value) {
    if (arr->size < MAX_SIZE) {
        arr->data[arr->size++] = value;
    }
}

void shuffleArray(DynamicArray *arr) {
    srand(time(0));
    for (int i = arr->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray *arr = createArray();
    for (int i = 0; i < 10; i++) {
        addElement(arr, i);
    }
    shuffleArray(arr);
    printArray(arr);
    free(arr->data);
    free(arr);
    return 0;
}