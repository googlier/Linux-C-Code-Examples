#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int length;
} Array;

void initializeArray(Array *array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array->data[i] = rand() % 100;
    }
    array->length = ARRAY_SIZE;
}

void printArray(Array *array) {
    for (int i = 0; i < array->length; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

Array* mergeArrays(Array *array1, Array *array2) {
    Array *mergedArray = (Array*)malloc(sizeof(Array));
    mergedArray->length = array1->length + array2->length;
    for (int i = 0; i < array1->length; i++) {
        mergedArray->data[i] = array1->data[i];
    }
    for (int i = 0; i < array2->length; i++) {
        mergedArray->data[i + array1->length] = array2->data[i];
    }
    return mergedArray;
}

int main() {
    srand(time(0));
    Array array1, array2, *mergedArray;
    initializeArray(&array1);
    initializeArray(&array2);
    mergedArray = mergeArrays(&array1, &array2);
    printf("Array 1: ");
    printArray(&array1);
    printf("Array 2: ");
    printArray(&array2);
    printf("Merged Array: ");
    printArray(mergedArray);
    free(mergedArray);
    return 0;
}