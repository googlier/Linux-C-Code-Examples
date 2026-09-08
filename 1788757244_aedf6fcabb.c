#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray *array = malloc(sizeof(DynamicArray));
    array->data = malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void destroyDynamicArray(DynamicArray *array) {
    free(array->data);
    free(array);
}

void insertElement(DynamicArray *array, int element, int index) {
    array->data[index] = element;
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

    DynamicArray *array = createDynamicArray(ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        insertElement(array, i, i);
    }

    shuffleArray(array);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");

    destroyDynamicArray(array);

    return 0;
}