#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Function to fill array with random numbers
void fillArray(int arr[]) {
    srand(time(0));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }
}

// Function to find maximum number in array
int findMax(int arr[]) {
    int max = arr[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

int main() {
    int arr[ARRAY_SIZE];
    fillArray(arr);
    int max = findMax(arr);
    Singleton* singleton = getInstance();
    singleton->data = max;
    printf("Maximum number in array: %d\n", singleton->data);
    return 0;
}