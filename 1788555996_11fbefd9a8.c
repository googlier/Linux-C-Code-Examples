#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation in C
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100; // Random value initialization
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}