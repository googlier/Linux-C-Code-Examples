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
        instance.value = rand();
        initialized = 1;
    }
    return &instance;
}

void printRandomValue() {
    Singleton* instance = getInstance();
    printf("Random Value: %d\n", instance->value);
}

int main() {
    srand(time(0));
    printRandomValue();
    return 0;
}