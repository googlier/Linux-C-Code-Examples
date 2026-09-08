#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Singleton* instance = getInstance();
    printf("Random Number: %d\n", instance->value);
    return 0;
}