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
    void (*create)(int);
} Factory;

void createSingleton(Factory* factory, int value) {
    Singleton* instance = getInstance();
    instance->value = value;
}

Factory factory = {createSingleton};

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    factory.create(&factory, randomValue);
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);
    return 0;
}