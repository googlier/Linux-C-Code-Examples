#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1: Value doubled: %d\n", value * 2);
}

void strategy2(int value) {
    printf("Strategy 2: Value halved: %d\n", value / 2);
}

// Factory Method Pattern
typedef struct {
    Strategy* (*createStrategy)();
} Factory;

Strategy* createStrategy1() {
    return &((Strategy){strategy1});
}

Strategy* createStrategy2() {
    return &((Strategy){strategy2});
}

Factory* createFactory(int type) {
    static Factory* factories[2];
    if (factories[type] == NULL) {
        factories[type] = (Factory*)malloc(sizeof(Factory));
        if (type == 0) {
            factories[type]->createStrategy = createStrategy1;
        } else {
            factories[type]->createStrategy = createStrategy2;
        }
    }
    return factories[type];
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    int value = singleton->value;

    Factory* factory = createFactory(rand() % 2);
    Strategy* strategy = factory->createStrategy();
    strategy->execute(value);

    return 0;
}