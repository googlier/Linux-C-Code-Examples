#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern Implementation
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategyA(int value) {
    return value * 2;
}

int strategyB(int value) {
    return value + 10;
}

// Factory Pattern Implementation
typedef struct Factory {
    Strategy* (*createStrategy)();
} Factory;

Factory* createFactory(int type) {
    static Factory* factoryA = NULL;
    static Factory* factoryB = NULL;
    if (type == 0) {
        if (factoryA == NULL) {
            factoryA = (Factory*)malloc(sizeof(Factory));
            factoryA->createStrategy = strategyA;
        }
        return factoryA;
    } else {
        if (factoryB == NULL) {
            factoryB = (Factory*)malloc(sizeof(Factory));
            factoryB->createStrategy = strategyB;
        }
        return factoryB;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Factory* factory = createFactory(rand() % 2);
    Strategy* strategy = factory->createStrategy();

    int input = rand() % 10;
    int result = strategy->execute(input);
    printf("Result: %d\n", result);

    return 0;
}