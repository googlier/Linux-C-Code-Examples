#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100; // Initialize with a random value
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(0)); // Seed for random number generation
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);
    return 0;
}