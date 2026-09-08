#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCE) {
        instance.value = rand();
        instanceCount++;
    }

    return &instance;
}

// Problem: Generate a random number between 1 and 100 and print it
int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Random Number: %d\n", singleton->value);
    return 0;
}