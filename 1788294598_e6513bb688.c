#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100; // Random value between 0 and 99
    }
    return instance.instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Singleton* instance = getSingletonInstance();
    printf("Singleton value: %d\n", instance->value);
    return 0;
}