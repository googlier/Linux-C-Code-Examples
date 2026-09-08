#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

Object* objects[MAX_OBJECTS];
int object_count = 0;

Object* get_object(int index) {
    if (index < 0 || index >= object_count) {
        return NULL;
    }
    return objects[index];
}

Object* create_object(int data) {
    if (object_count >= MAX_OBJECTS) {
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->data = data;
    objects[object_count++] = obj;
    return obj;
}

void destroy_objects() {
    for (int i = 0; i < object_count; i++) {
        free(objects[i]);
    }
    object_count = 0;
}

// Problem: Generate a random number and find its position in a sorted array

int binary_search(int arr[], int size, int target) {
    int low = 0, high = size - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int main() {
    srand(time(0));
    int size = 10;
    int arr[size];
    for (int i = 0; i < size; i++) {
        arr[i] = i * 10;
    }

    int target = rand() % 100;
    int position = binary_search(arr, size, target);

    if (position != -1) {
        printf("Element found at position %d\n", position);
    } else {
        printf("Element not found\n");
    }

    return 0;
}