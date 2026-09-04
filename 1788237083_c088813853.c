#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = rand() % 100; // Initialize with a random number
    }
    return instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Singleton* singletonInstance = getInstance();
    printf("Singleton Instance Value: %d\n", singletonInstance->instance);
    return 0;
}