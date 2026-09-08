#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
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

void printSingletonValue() {
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
}

int main() {
    srand(time(0));
    printSingletonValue();
    return 0;
}