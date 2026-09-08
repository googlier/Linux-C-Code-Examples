#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void executeA(void) {
    printf("Executing Strategy A\n");
}

void executeB(void) {
    printf("Executing Strategy B\n");
}

Strategy* createStrategy(int choice) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (choice == 1) {
        strategy->execute = executeA;
    } else {
        strategy->execute = executeB;
    }
    return strategy;
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Factory* createFactory(void) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->createStrategy = createStrategy;
    return factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = createFactory();
    Strategy* strategy = factory->createStrategy(rand() % 2 + 1);
    strategy->execute();
    free(strategy);
    free(factory);
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
    free(singleton);
    return 0;
}