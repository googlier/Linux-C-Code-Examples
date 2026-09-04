#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
#define INSTANCE_ID 0

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instances[INSTANCE_ID].data = rand() % 100;
        instanceCount++;
    }
    return &instances[INSTANCE_ID];
}

// Problem: Implement a function to generate a random number within a given range using the Singleton design pattern.

int getRandomNumber(int min, int max) {
    Singleton* singleton = getInstance();
    return min + (singleton->data % (max - min + 1));
}

int main() {
    srand(time(NULL));
    int min = 10;
    int max = 50;
    int randomNum = getRandomNumber(min, max);
    printf("Random Number between %d and %d: %d\n", min, max, randomNum);
    return 0;
}