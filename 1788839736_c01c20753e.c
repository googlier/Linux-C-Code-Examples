#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int *data;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray *array = (DynamicArray*) malloc(sizeof(DynamicArray));
    array->data = (int*) malloc(size * sizeof(int));
    array->size = size;
    return array;
}

void insert(DynamicArray *array, int value) {
    array->data[array->size++] = value;
}

void shuffle(DynamicArray *array) {
    srand(time(NULL));
    for (int i = array->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array->data[i];
        array->data[i] = array->data[j];
        array->data[j] = temp;
    }
}

int main() {
    DynamicArray *array = createDynamicArray(ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert(array, i);
    }

    printf("Original Array:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");

    shuffle(array);

    printf("Shuffled Array:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");

    free(array->data);
    free(array);

    return 0;
}