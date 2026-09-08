#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (instance == NULL) {
            return NULL;
        }
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Find the second smallest number in an array using Singleton Design Pattern

int findSecondSmallest() {
    int* arr = getInstance();
    if (arr == NULL) {
        return -1;
    }
    int smallest = arr[0], secondSmallest = arr[1];
    if (secondSmallest < smallest) {
        int temp = smallest;
        smallest = secondSmallest;
        secondSmallest = temp;
    }
    for (int i = 2; i < ARRAY_SIZE; i++) {
        if (arr[i] < smallest) {
            secondSmallest = smallest;
            smallest = arr[i];
        } else if (arr[i] < secondSmallest && arr[i] != smallest) {
            secondSmallest = arr[i];
        }
    }
    freeInstance();
    return secondSmallest;
}

int main() {
    printf("The second smallest number in the array is: %d\n", findSecondSmallest());
    return 0;
}