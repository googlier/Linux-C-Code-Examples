#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100; // Random value between 0 and 99
    return &instance;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Singleton* singleton = getInstance();
    printf("Random value from Singleton: %d\n", singleton->value);

    return 0;
}