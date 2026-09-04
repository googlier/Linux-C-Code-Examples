#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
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

void setStrategy(Strategy *strategy, int (*func)(int, int)) {
    strategy->execute = func;
}

// Factory Method Pattern
typedef struct Factory {
    Strategy *createStrategy();
} Factory;

Factory *createFactory() {
    Factory *factory = (Factory*) malloc(sizeof(Factory));
    return factory;
}

Strategy *Factory_createStrategy(Factory *factory) {
    Strategy *strategy = (Strategy*) malloc(sizeof(Strategy));
    setStrategy(strategy, add);
    return strategy;
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Factory *factory = createFactory();
    Strategy *strategy = Factory_createStrategy(factory);

    int result = strategy->execute(10, 5);
    printf("Strategy Result: %d\n", result);

    free(factory);
    free(strategy);

    return 0;
}