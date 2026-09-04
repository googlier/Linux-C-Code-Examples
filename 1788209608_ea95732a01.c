#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct {
    int value;
    int (*generateValue)();
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % MAX_VALUE + 1;
        instance.generateValue = generateValue;
        initialized = 1;
    }
    return &instance;
}

int generateValue() {
    return getInstance()->value;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Generated value: %d\n", singleton->generateValue());
    return 0;
}