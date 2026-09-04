#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*generateRandomValue)();
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = 0;
        instance.generateRandomValue = generateRandomValue;
        initialized = 1;
    }
    return &instance;
}

int generateRandomValue() {
    srand(time(0));
    return rand() % 100;
}

void displayValue() {
    Singleton* instance = getInstance();
    printf("Current Value: %d\n", instance->value);
}

int main() {
    getInstance()->value = getInstance()->generateRandomValue();
    displayValue();
    return 0;
}