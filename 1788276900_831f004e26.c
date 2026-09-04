#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_index = 0;

Object* create_object(int data) {
    if (pool_index >= MAX_OBJECTS) {
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->data = data;
    object_pool[pool_index++] = obj;
    return obj;
}

void destroy_object(Object* obj) {
    for (int i = 0; i < pool_index; i++) {
        if (object_pool[i] == obj) {
            free(obj);
            object_pool[i] = NULL;
            break;
        }
    }
}

// Problem: Implement a function to find the maximum value in an array using the Singleton pattern

int find_max(int* arr, int size) {
    Object* max_obj = create_object(arr[0]);
    for (int i = 1; i < size; i++) {
        if (arr[i] > max_obj->data) {
            destroy_object(max_obj);
            max_obj = create_object(arr[i]);
        }
    }
    int max_value = max_obj->data;
    destroy_object(max_obj);
    return max_value;
}

int main() {
    int arr[] = {5, 3, 9, 1, 10, 2};
    int size = sizeof(arr) / sizeof(arr[0]);
    int max = find_max(arr, size);
    printf("Maximum value: %d\n", max);
    return 0;
}