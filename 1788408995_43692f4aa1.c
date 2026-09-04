#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->count = 0;
    return array;
}

void addElement(DynamicArray* array, int element) {
    if (array->count < ARRAY_SIZE) {
        array->data[array->count] = element;
        array->count++;
    } else {
        printf("Array is full\n");
    }
}

int removeElement(DynamicArray* array, int index) {
    if (index >= 0 && index < array->count) {
        int value = array->data[index];
        for (int i = index; i < array->count - 1; i++) {
            array->data[i] = array->data[i + 1];
        }
        array->count--;
        return value;
    } else {
        printf("Invalid index\n");
        return -1;
    }
}

void printArray(DynamicArray* array) {
    for (int i = 0; i < array->count; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray* array = createDynamicArray();
    
    for (int i = 0; i < 15; i++) {
        addElement(array, rand() % 100);
    }
    
    printArray(array);
    
    for (int i = 0; i < 5; i++) {
        removeElement(array, rand() % array->count);
    }
    
    printArray(array);
    
    free(array);
    return 0;
}