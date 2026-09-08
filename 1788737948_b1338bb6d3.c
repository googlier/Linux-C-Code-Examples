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
    int (*createInstance)();
} Factory;

void* createSingletonInstance() {
    return getInstance();
}

Factory factory = {
    .createInstance = createSingletonInstance
};

int main() {
    srand(time(0));
    Singleton* singleton = factory.createInstance();
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}