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

// Factory Design Pattern
typedef struct {
    void (*create)();
} Factory;

void createSingleton() {
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
}

Factory factory = { createSingleton };

int main() {
    srand(time(0));

    factory.create();

    return 0;
}