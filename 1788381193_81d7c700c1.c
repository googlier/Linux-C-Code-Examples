#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->value = rand() % 100;
            instance->instance = instance;
        }
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d + 5 = %d\n", num, num + 5);
}

void strategyC(int num) {
    printf("Strategy C: %d ^ 2 = %d\n", num, num * num);
}

// Factory Design Pattern
typedef struct StrategyFactory {
    Strategy createStrategy(char *strategyType);
} StrategyFactory;

StrategyFactory* createStrategyFactory() {
    StrategyFactory *factory = (StrategyFactory*)malloc(sizeof(StrategyFactory));
    if (factory != NULL) {
        factory->createStrategy = (Strategy (*)(char *))malloc(sizeof(Strategy (*)(char *)));
        factory->createStrategy = (Strategy (*)(char *))malloc(sizeof(Strategy (*)(char *)));
        factory->createStrategy = (Strategy (*)(char *))malloc(sizeof(Strategy (*)(char *)));
        factory->createStrategy[0] = strategyA;
        factory->createStrategy[1] = strategyB;
        factory->createStrategy[2] = strategyC;
    }
    return factory;
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    StrategyFactory *factory = createStrategyFactory();
    Strategy strategy = factory->createStrategy[rand() % 3];
    strategy(singleton->value);

    free(singleton);
    free(factory);

    return 0;
}