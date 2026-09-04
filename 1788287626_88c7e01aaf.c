#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Problem: Implement a function that returns the maximum number in an array using the Singleton pattern.

int findMax(int arr[], int n) {
    Singleton* singleton = getInstance();
    if (n == 0) return arr[0];
    if (singleton->data < arr[0]) {
        singleton->data = arr[0];
    }
    return findMax(arr + 1, n - 1);
}

int main() {
    srand(time(0));
    int arr[] = {3, 5, 2, 8, 1, 9, 4, 7, 6};
    int n = sizeof(arr) / sizeof(arr[0]);
    printf("Maximum number: %d\n", findMax(arr, n));
    return 0;
}