#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton instances[MAX_INSTANCES] = {0};
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instances[instanceCount].data = data;
        instanceCount++;
    }
    return &instances[0];
}

// Problem: Generate a random number between 1 and 100 and print it only once using Singleton pattern

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;
    Singleton* singletonInstance = getInstance(randomNumber);
    printf("Random Number: %d\n", singletonInstance->data);
    return 0;
}