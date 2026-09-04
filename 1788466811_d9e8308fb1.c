#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)();
} Factory;

Factory* getFactory(int type) {
    static Factory factoryA = {strategyA};
    static Factory factoryB = {strategyB};
    if (type == SINGLETON_INSTANCE) {
        return &factoryA;
    } else {
        return &factoryB;
    }
}

int main() {
    srand(time(NULL));

    Factory* factory = getFactory(SINGLETON_INSTANCE);
    Strategy* strategy = factory->createStrategy();

    printf("Singleton Value: %d\n", getInstance()->value);
    strategy->execute();

    return 0;
}