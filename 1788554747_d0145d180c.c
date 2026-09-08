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
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)();
} Factory;

void createSingleton() {
    Singleton* instance = getInstance();
    printf("Singleton value: %d\n", instance->value);
}

Factory factory = {createSingleton};

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void executeFactory() {
    factory.create();
}

Strategy strategy = {executeFactory};

int main() {
    srand(time(NULL));
    strategy.execute();
    return 0;
}