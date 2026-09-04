#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100; // Initialize with a random value between 0 and 99
    return &instance;
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Singleton* instance = getInstance();
    printf("Random value: %d\n", instance->value);

    return 0;
}