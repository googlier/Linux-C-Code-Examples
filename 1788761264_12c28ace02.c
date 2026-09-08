#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100; // Initialize with a random value
    return &instance;
}

int main() {
    srand(time(0)); // Seed for random number generation

    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Value in instance1: %d\n", instance1->value);
    printf("Value in instance2: %d\n", instance2->value);

    return 0;
}