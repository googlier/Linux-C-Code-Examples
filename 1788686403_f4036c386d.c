#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->size = 0;
    return array;
}

void insert(DynamicArray* array, int value) {
    if (array->size < ARRAY_SIZE) {
        array->data[array->size++] = value;
    }
}

int search(DynamicArray* array, int value) {
    for (int i = 0; i < array->size; i++) {
        if (array->data[i] == value) {
            return i;
        }
    }
    return -1;
}

void destroyDynamicArray(DynamicArray* array) {
    free(array);
}

int main() {
    srand(time(0));
    DynamicArray* array = createDynamicArray();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert(array, rand() % 100);
    }
    int searchValue = rand() % 100;
    int index = search(array, searchValue);
    if (index != -1) {
        printf("Value %d found at index %d\n", searchValue, index);
    } else {
        printf("Value %d not found\n", searchValue);
    }
    destroyDynamicArray(array);
    return 0;
}