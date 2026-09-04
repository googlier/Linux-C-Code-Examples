#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} Array;

typedef struct {
    Array* arr;
    int size;
} ArrayWrapper;

void initializeArray(Array* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void* createArrayWrapper() {
    ArrayWrapper* wrapper = (ArrayWrapper*)malloc(sizeof(ArrayWrapper));
    wrapper->arr = (Array*)malloc(sizeof(Array));
    initializeArray(wrapper->arr);
    wrapper->size = ARRAY_SIZE;
    return wrapper;
}

void deleteArrayWrapper(void* wrapper) {
    ArrayWrapper* arrWrapper = (ArrayWrapper*)wrapper;
    free(arrWrapper->arr);
    free(arrWrapper);
}

int main() {
    srand(time(0));
    void* arrayWrapper = createArrayWrapper();
    ArrayWrapper* arrWrapper = (ArrayWrapper*)arrayWrapper;
    printf("Original Array: ");
    printArray(arrWrapper->arr);

    int* temp = (int*)malloc(arrWrapper->size * sizeof(int));
    for (int i = 0; i < arrWrapper->size; i++) {
        temp[i] = arrWrapper->arr->data[i];
    }

    for (int i = 0; i < arrWrapper->size; i++) {
        arrWrapper->arr->data[i] = temp[arrWrapper->size - i - 1];
    }

    printf("Reversed Array: ");
    printArray(arrWrapper->arr);

    deleteArrayWrapper(arrayWrapper);
    free(temp);
    return 0;
}