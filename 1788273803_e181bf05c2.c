#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton *getInstance(int value) {
    static Singleton instance;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        instance.data = value;
        instance.instance = &instance;
        instanceCount++;
    }

    return instance.instance;
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;

    Singleton *singleton = getInstance(value);
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}