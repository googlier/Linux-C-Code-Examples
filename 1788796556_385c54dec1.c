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

void printSingletonValue() {
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);
}

int main() {
    srand(time(0));
    printSingletonValue();
    printSingletonValue();
    return 0;
}