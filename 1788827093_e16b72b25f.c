#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.value == 0) {
        instance.value = rand() % MAX_VALUE + 1;
    }
    return &instance;
}

// Problem: Generate a random number between 1 and 100 and print it using a Singleton pattern

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Random number: %d\n", singleton->value);
    return 0;
}