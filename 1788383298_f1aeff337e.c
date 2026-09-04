#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy strategies[] = {{add}, {subtract}};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)();
} Factory;

Factory factories[] = {{getInstance}};
int factoryCount = sizeof(factories) / sizeof(factories[0]);

int main() {
    srand(time(NULL));

    Factory* factory = factories[rand() % factoryCount];
    Strategy* strategy = factory->createStrategy();

    int a = rand() % 50;
    int b = rand() % 50;

    int result = strategy->execute(a, b);
    printf("Result: %d\n", result);

    return 0;
}