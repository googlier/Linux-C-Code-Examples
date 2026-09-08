#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL && MAX_INSTANCE > 0) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
        MAX_INSTANCE--;
    }
    return instance;
}

// Problem: Implement a function to find the maximum number in an array using a singleton pattern

int findMax(int* arr, int size) {
    Singleton* singleton = getInstance(arr[0]);
    for (int i = 1; i < size; i++) {
        if (arr[i] > singleton->value) {
            singleton->value = arr[i];
        }
    }
    return singleton->value;
}

int main() {
    srand(time(0));
    int size = rand() % 10 + 1;
    int arr[size];

    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }

    int max = findMax(arr, size);
    printf("Max value: %d\n", max);

    return 0;
}