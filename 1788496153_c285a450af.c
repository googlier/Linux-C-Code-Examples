#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    int value;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_index = 0;

Object* getObject(int value) {
    if (pool_index < MAX_OBJECTS) {
        Object* obj = (Object*)malloc(sizeof(Object));
        obj->id = pool_index++;
        obj->value = value;
        object_pool[obj->id] = obj;
        return obj;
    } else {
        printf("Object pool is full\n");
        return NULL;
    }
}

void freeObject(int id) {
    if (id >= 0 && id < MAX_OBJECTS) {
        free(object_pool[id]);
        object_pool[id] = NULL;
    } else {
        printf("Invalid object ID\n");
    }
}

// Problem: Implement a function to find the maximum value in an array using a pointer to a function
int findMax(int* arr, int size) {
    if (size <= 0) return -1;
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

int main() {
    srand(time(0));

    int arr[] = {5, 3, 8, 1, 9};
    int size = sizeof(arr) / sizeof(arr[0]);

    int max_value = findMax(arr, size);
    printf("Maximum value: %d\n", max_value);

    return 0;
}