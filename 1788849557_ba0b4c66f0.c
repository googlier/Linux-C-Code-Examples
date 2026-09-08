#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        srand(time(NULL));
        instance.value = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

// Problem: Generate a random number between 0 and 99 and print it
int main() {
    Singleton* singleton = getInstance();
    printf("Random number: %d\n", singleton->value);
    return 0;
}