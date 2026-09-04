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
    for (int i = 0; i < ARRAY_SIZE; i++) {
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
    for (int i = array->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array->data[i];
        array->data[i] = array->data[j];
        array->data[j] = temp;
    }
}

int main() {
    srand(time(NULL));
    DynamicArray array;
    initializeArray(&array);
    printf("Original array: ");
    printArray(&array);
    shuffleArray(&array);
    printf("Shuffled array: ");
    printArray(&array);
    free(array.data);
    return 0;
}