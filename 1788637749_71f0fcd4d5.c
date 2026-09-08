#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int value;
    int id;
} Object;

Object* objectPool[MAX_OBJECTS];
int poolIndex = 0;

Object* getObject(int value) {
    if (poolIndex >= MAX_OBJECTS) {
        printf("Object pool full!\n");
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->value = value;
    obj->id = poolIndex;
    objectPool[poolIndex++] = obj;
    return obj;
}

void freeObject(Object* obj) {
    for (int i = 0; i < poolIndex; i++) {
        if (objectPool[i] == obj) {
            free(obj);
            objectPool[i] = NULL;
            return;
        }
    }
    printf("Object not found in pool!\n");
}

// Problem: Implement a function to find the maximum value in an array of integers using a singleton pattern.

int findMax(int arr[], int size) {
    if (size <= 0) return -1;
    Object* maxObj = getObject(arr[0]);
    if (maxObj == NULL) return -1;
    for (int i = 1; i < size; i++) {
        if (arr[i] > maxObj->value) {
            freeObject(maxObj);
            maxObj = getObject(arr[i]);
            if (maxObj == NULL) return -1;
        }
    }
    int maxVal = maxObj->value;
    freeObject(maxObj);
    return maxVal;
}

int main() {
    srand(time(NULL));
    int arr[10];
    for (int i = 0; i < 10; i++) {
        arr[i] = rand() % 100;
    }
    int max = findMax(arr, 10);
    printf("Maximum value in array: %d\n", max);
    return 0;
}