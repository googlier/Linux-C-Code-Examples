#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeAdd(int a) {
    printf("Added: %d\n", a);
}

void executeMultiply(int a) {
    printf("Multiplied by 2: %d\n", a * 2);
}

Strategy strategies[] = {
    { executeAdd },
    { executeMultiply }
};

// Factory Pattern
typedef struct Factory {
    Strategy* (*createStrategy)();
} Factory;

Factory* createFactory() {
    static Factory *factory = NULL;
    if (factory == NULL) {
        factory = (Factory*)malloc(sizeof(Factory));
        factory->createStrategy = (Strategy* (*)())rand;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = createFactory();
    Strategy* strategy = factory->createStrategy();

    Singleton* singleton = getInstance(10);
    printf("Singleton Value: %d\n", singleton->value);

    int randomValue = rand() % 100;
    printf("Random Value: %d\n", randomValue);

    strategy->execute(randomValue);

    return 0;
}