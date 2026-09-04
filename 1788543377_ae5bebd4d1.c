#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*createInstance)();
} Factory;

void createInstance() {
    Singleton* instance = getInstance();
    instance->value = rand() % 100;
}

Factory factory = {createInstance};

int main() {
    srand(time(0));
    factory.createInstance();
    Singleton* instance = getInstance();
    printf("Random Value: %d\n", instance->value);
    return 0;
}