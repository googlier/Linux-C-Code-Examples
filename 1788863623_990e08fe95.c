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

void displayValue() {
    Singleton* instance = getInstance();
    printf("Current Value: %d\n", instance->value);
}

int main() {
    srand(time(0)); // Seed for random number generation
    displayValue();
    return 0;
}