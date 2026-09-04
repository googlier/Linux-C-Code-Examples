#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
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

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int addOne(int num) {
    return num + 1;
}

int multiplyByTwo(int num) {
    return num * 2;
}

void applyStrategy(Strategy* strategy, int num) {
    printf("%d\n", strategy->execute(num));
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    setValue(singleton, 10);
    printf("Singleton Value: %d\n", getValue(singleton));

    Strategy strategy;
    strategy.execute = addOne;
    applyStrategy(&strategy, getValue(singleton));

    strategy.execute = multiplyByTwo;
    applyStrategy(&strategy, getValue(singleton));

    return 0;
}