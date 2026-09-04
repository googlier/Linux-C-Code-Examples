#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    if (array == NULL) {
        return NULL;
    }
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array->data[i] = rand() % 100;
    }
    return array;
}

void destroyDynamicArray(DynamicArray* array) {
    if (array != NULL) {
        free(array);
    }
}

void printArray(DynamicArray* array) {
    if (array == NULL) {
        return;
    }
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    DynamicArray* array = createDynamicArray();
    if (array == NULL) {
        printf("Failed to create dynamic array\n");
        return 1;
    }

    printf("Original array:\n");
    printArray(array);

    // Shuffle array using Fisher-Yates algorithm
    for (int i = ARRAY_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array->data[i];
        array->data[i] = array->data[j];
        array->data[j] = temp;
    }

    printf("Shuffled array:\n");
    printArray(array);

    destroyDynamicArray(array);
    return 0;
}