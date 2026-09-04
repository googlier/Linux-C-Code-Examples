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
    int (*createInstance)();
} Factory;

Factory* getFactory() {
    static Factory factory;
    factory.createInstance = getInstance;
    return &factory;
}

int main() {
    srand(time(0));
    int randomNumber = rand() % 100;
    getInstance()->value = randomNumber;
    Factory* factory = getFactory();
    Singleton* singleton = factory->createInstance();
    printf("Random Number: %d\n", singleton->value);
    return 0;
}