```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

Object* ObjectPool[MAX_OBJECTS];
int poolSize = 0;

Object* getObject() {
    if (poolSize > 0) {
        poolSize--;
        return ObjectPool[poolSize];
    } else {
        Object* obj = (Object*)malloc(sizeof(Object));
        if (obj != NULL) {
            obj->data = rand() % 100;
        }
        return obj;
    }
}

void releaseObject(Object* obj) {
    if (poolSize < MAX_OBJECTS) {
        ObjectPool[poolSize++] = obj;
    } else {
        free(obj);
    }
}

// Problem: Implement a function to find the maximum number in an array using a stack.

void findMaxInArray(int* arr, int size) {
    if (size <= 0) {
        printf("Array is empty\n");
        return;
    }

    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    printf("Maximum number in the array: %d\n", max);
}

int main() {
    srand(time(NULL));
    int arraySize = rand() % 10 + 1;
    int* array = (int*)malloc(arraySize * sizeof(int));

    for (int i = 0; i < arraySize; i++) {
        array[i] = rand() % 100;
    }

    findMaxInArray(array, arraySize);

    free(array);
    return 0;
}
```