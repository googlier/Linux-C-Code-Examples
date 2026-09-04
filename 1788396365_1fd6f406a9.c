#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*create)();
} Factory;

void createSingletonFactory() {
    Factory factory = {getInstance};
    factory.create();
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton instance.
int main() {
    srand(time(NULL));
    createSingletonFactory();
    Singleton* instance = getInstance();
    printf("Random number: %d\n", instance->value);
    return 0;
}