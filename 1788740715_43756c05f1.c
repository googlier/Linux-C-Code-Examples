#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *data;
    int size;
} Array;

typedef struct {
    Array *array;
} ArrayAdapter;

Array* createArray(int size) {
    Array *array = malloc(sizeof(Array));
    array->data = malloc(size * sizeof(int));
    array->size = size;
    for (int i = 0; i < size; i++) {
        array->data[i] = rand() % 100;
    }
    return array;
}

void displayArray(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

void reverseArray(Array *array) {
    for (int i = 0; i < array->size / 2; i++) {
        int temp = array->data[i];
        array->data[i] = array->data[array->size - i - 1];
        array->data[array->size - i - 1] = temp;
    }
}

Adapter* createAdapter(Array *array) {
    ArrayAdapter *adapter = malloc(sizeof(ArrayAdapter));
    adapter->array = array;
    return adapter;
}

void processArray(Adapter *adapter) {
    reverseArray(adapter->array);
}

int main() {
    srand(time(NULL));
    Array *array = createArray(ARRAY_SIZE);
    printf("Original Array: ");
    displayArray(array);

    Adapter *adapter = createAdapter(array);
    processArray(adapter);

    printf("Processed Array: ");
    displayArray(array);

    free(array->data);
    free(array);
    free(adapter);

    return 0;
}