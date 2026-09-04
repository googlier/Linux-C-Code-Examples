#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} DynamicArray;

void initializeArray(DynamicArray *array) {
    array->data = (int *)malloc(ARRAY_SIZE * sizeof(int));
    array->size = ARRAY_SIZE;
}

void populateArray(DynamicArray *array) {
    srand(time(0));
    for (int i = 0; i < array->size; i++) {
        array->data[i] = rand() % 100;
    }
}

void printArray(DynamicArray *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void shuffleArray(DynamicArray *array) {
    srand(time(0));
    for (int i = array->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array->data[i];
        array->data[i] = array->data[j];
        array->data[j] = temp;
    }
}

int main() {
    DynamicArray array;
    initializeArray(&array);
    populateArray(&array);
    printf("Original Array: ");
    printArray(&array);
    shuffleArray(&array);
    printf("Shuffled Array: ");
    printArray(&array);
    free(array.data);
    return 0;
}