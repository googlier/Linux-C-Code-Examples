#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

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

// Factory Method Design Pattern
typedef struct {
    void (*generate)(int*);
} Factory;

void intFactory(int* value) {
    *value = rand() % 100;
}

Factory factory = {intFactory};

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Factory Method Pattern Usage
    int randomValue;
    factory.generate(&randomValue);
    printf("Factory Value: %d\n", randomValue);

    return 0;
}