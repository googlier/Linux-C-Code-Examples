#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCES] = {NULL};
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES && instance[instanceCount] == NULL) {
        instance[instanceCount] = (Singleton*)malloc(sizeof(Singleton));
        instance[instanceCount]->value = rand() % 100;
        instanceCount++;
    }
    return instance[0];
}

// Problem: Implement a function to find the maximum value in an array using the Singleton pattern

int findMax(int* array, int size) {
    Singleton* singleton = getInstance();
    singleton->value = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] > singleton->value) {
            singleton->value = array[i];
        }
    }
    return singleton->value;
}

int main() {
    srand(time(NULL));
    int array[10];
    for (int i = 0; i < 10; i++) {
        array[i] = rand() % 100;
    }

    int max = findMax(array, 10);
    printf("Max value: %d\n", max);

    return 0;
}