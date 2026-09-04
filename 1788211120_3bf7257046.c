#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int *data;
    int length;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray *arr = malloc(sizeof(DynamicArray));
    arr->data = malloc(SIZE * sizeof(int));
    arr->length = 0;
    return arr;
}

void addElement(DynamicArray *arr, int value) {
    arr->data[arr->length++] = value;
}

void shuffleArray(DynamicArray *arr) {
    srand(time(NULL));
    for (int i = arr->length - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->data[i];
        arr->data[i] = arr->data[j];
        arr->data[j] = temp;
    }
}

void printArray(DynamicArray *arr) {
    for (int i = 0; i < arr->length; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray *arr = createDynamicArray();
    for (int i = 0; i < SIZE; i++) {
        addElement(arr, i + 1);
    }
    printf("Original Array: ");
    printArray(arr);
    shuffleArray(arr);
    printf("Shuffled Array: ");
    printArray(arr);
    free(arr->data);
    free(arr);
    return 0;
}