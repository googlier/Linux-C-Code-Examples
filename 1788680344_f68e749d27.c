#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char* data;
    size_t size;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray* array = (DynamicArray*)malloc(sizeof(DynamicArray));
    array->data = (char*)malloc(1);
    array->data[0] = '\0';
    array->size = 0;
    return array;
}

void addElement(DynamicArray* array, char element) {
    array->data = (char*)realloc(array->data, array->size + 2);
    array->data[array->size] = element;
    array->data[array->size + 1] = '\0';
    array->size++;
}

void printArray(DynamicArray* array) {
    printf("%s\n", array->data);
}

void freeDynamicArray(DynamicArray* array) {
    free(array->data);
    free(array);
}

int main() {
    DynamicArray* array = createDynamicArray();
    addElement(array, 'H');
    addElement(array, 'e');
    addElement(array, 'l');
    addElement(array, 'l');
    addElement(array, 'o');
    printArray(array);
    freeDynamicArray(array);
    return 0;
}