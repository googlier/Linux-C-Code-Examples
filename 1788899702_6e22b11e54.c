#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100; // Random value between 0 and 99
    return &instance;
}

int main() {
    srand(time(0)); // Seed for random number generation

    Singleton* instance = getInstance();
    printf("Random value from Singleton: %d\n", instance->value);

    return 0;
}