#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy* getStrategy(char *type) {
    Strategy *strategy = (Strategy*)malloc(sizeof(Strategy));
    if (strcmp(type, "add") == 0) {
        strategy->execute = add;
    } else if (strcmp(type, "subtract") == 0) {
        strategy->execute = subtract;
    }
    return strategy;
}

// Factory Pattern
typedef struct Factory {
    Singleton* (*createSingleton)();
    Strategy* (*createStrategy)(char*);
} Factory;

Factory* getFactory() {
    Factory *factory = (Factory*)malloc(sizeof(Factory));
    factory->createSingleton = getInstance;
    factory->createStrategy = getStrategy;
    return factory;
}

int main() {
    srand(time(NULL));
    Factory *factory = getFactory();
    Singleton *singleton = factory->createSingleton();
    Strategy *strategy = factory->createStrategy("add");
    
    int result = strategy->execute(singleton->data, 10);
    printf("Result: %d\n", result);

    free(singleton);
    free(strategy);
    free(factory);

    return 0;
}