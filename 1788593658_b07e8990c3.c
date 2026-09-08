#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

void printValue(Singleton* instance) {
    printf("Singleton Value: %d\n", instance->value);
}

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printValue(instance);
    return 0;
}