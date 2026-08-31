```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instances[instanceCount].data = rand() % 100;
        instanceCount++;
    }
    return &instances[0];
}

// Problem: Generate a random number and store it in a Singleton instance
int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Random Number: %d\n", instance->data);
    return 0;
}
```