#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instanceCount++;
        instance.data = rand() % 100;
        return &instance;
    }
    return NULL;
}

// Strategy Pattern
typedef struct Strategy Strategy;
typedef struct {
    Strategy* (*execute)(int);
} Strategy;

Strategy* createAddStrategy() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = (StrategyExecute)add;
    return strategy;
}

Strategy* createSubtractStrategy() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = (StrategyExecute)subtract;
    return strategy;
}

int add(int a) {
    return a + 5;
}

int subtract(int a) {
    return a - 3;
}

// Factory Pattern
typedef struct Factory Factory;
typedef Strategy* (*FactoryCreateStrategy)(void);

Factory* createFactory(char* type) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    if (strcmp(type, "Add") == 0) {
        factory->createStrategy = createAddStrategy;
    } else if (strcmp(type, "Subtract") == 0) {
        factory->createStrategy = createSubtractStrategy;
    } else {
        factory->createStrategy = NULL;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        printf("Singleton Data: %d\n", singleton->data);
    } else {
        printf("Singleton instance limit reached\n");
    }

    Factory* factory = createFactory("Add");
    if (factory->createStrategy != NULL) {
        Strategy* strategy = factory->createStrategy();
        int result = strategy->execute(singleton->data);
        printf("Result: %d\n", result);
    } else {
        printf("Invalid strategy type\n");
    }

    free(factory);

    return 0;
}