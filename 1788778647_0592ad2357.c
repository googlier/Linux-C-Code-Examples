#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value * 2);
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Factory getFactory(int type) {
    Factory factory;
    if (type == 1) {
        factory.createStrategy = strategyA;
    } else {
        factory.createStrategy = strategyB;
    }
    return factory;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    int value = singleton->value;

    int type = rand() % 2 + 1;
    Factory factory = getFactory(type);
    Strategy* strategy = factory.createStrategy(value);
    strategy->execute(value);

    return 0;
}