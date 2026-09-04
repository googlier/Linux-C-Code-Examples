#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        instance.instance = &instance;
        initialized = 1;
    }
    return instance.instance;
}

// Problem: Generate a random number between 1 and 100 and store it in a Singleton instance
// Print the value of the Singleton instance

int main() {
    srand(time(0));
    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);
    return 0;
}