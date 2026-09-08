#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
    void (*createInstance)();
} Factory;

void createSingletonInstance() {
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
}

Factory factory = {
    .createInstance = createSingletonInstance
};

int main() {
    srand(time(NULL));
    factory.createInstance();
    return 0;
}