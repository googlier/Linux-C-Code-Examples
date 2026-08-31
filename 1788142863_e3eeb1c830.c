```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1: Value doubled: %d\n", value * 2);
}

void strategy2(int value) {
    printf("Strategy 2: Value tripled: %d\n", value * 3);
}

void executeStrategy(Strategy* strategy, int value) {
    if (strategy != NULL) {
        strategy->execute(value);
    }
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getSingletonInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    Strategy strategy1Instance = {strategy1};
    Strategy strategy2Instance = {strategy2};

    executeStrategy(&strategy1Instance, singletonInstance->value);
    executeStrategy(&strategy2Instance, singletonInstance->value);

    return 0;
}
```