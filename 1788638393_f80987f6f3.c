#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    int count;
} Singleton;

Singleton *instance = NULL;
int instance_count = 0;

Singleton* getSingletonInstance(int *data, int count) {
    if (instance == NULL && instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->count = count;
        instance_count++;
    }
    return instance;
}

// Problem: Implement a function to reverse the elements of an array using the Singleton design pattern

int* reverseArray(int *arr, int count) {
    Singleton *singleton = getSingletonInstance(arr, count);
    int *reversed = (int*)malloc(count * sizeof(int));
    for (int i = 0; i < count; i++) {
        reversed[i] = singleton->data[count - i - 1];
    }
    return reversed;
}

int main() {
    srand(time(NULL));
    int count = rand() % 10 + 1;
    int *arr = (int*)malloc(count * sizeof(int));
    for (int i = 0; i < count; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original Array: ");
    for (int i = 0; i < count; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    int *reversed = reverseArray(arr, count);
    printf("Reversed Array: ");
    for (int i = 0; i < count; i++) {
        printf("%d ", reversed[i]);
    }
    printf("\n");

    free(arr);
    free(reversed);
    if (instance != NULL) {
        free(instance->data);
        free(instance);
    }

    return 0;
}