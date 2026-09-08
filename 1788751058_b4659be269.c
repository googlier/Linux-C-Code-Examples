#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* myMalloc(size_t size) {
    void* ptr = malloc(size);
    if (!ptr) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

void myFree(void* ptr) {
    free(ptr);
}

typedef struct {
    int value;
} Node;

typedef struct {
    Node* data;
    int size;
    int capacity;
} DynamicArray;

DynamicArray* createDynamicArray() {
    DynamicArray* arr = (DynamicArray*)myMalloc(sizeof(DynamicArray));
    arr->data = NULL;
    arr->size = 0;
    arr->capacity = 0;
    return arr;
}

void resizeDynamicArray(DynamicArray* arr, int newCapacity) {
    Node* newData = (Node*)myMalloc(newCapacity * sizeof(Node));
    for (int i = 0; i < arr->size; i++) {
        newData[i] = arr->data[i];
    }
    myFree(arr->data);
    arr->data = newData;
    arr->capacity = newCapacity;
}

void addElement(DynamicArray* arr, int value) {
    if (arr->size == arr->capacity) {
        resizeDynamicArray(arr, arr->capacity ? arr->capacity * 2 : 1);
    }
    arr->data[arr->size++] = (Node){value};
}

void printDynamicArray(DynamicArray* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray* arr = createDynamicArray();
    for (int i = 0; i < 10; i++) {
        addElement(arr, rand() % 100);
    }
    printDynamicArray(arr);
    myFree(arr->data);
    myFree(arr);
    return 0;
}