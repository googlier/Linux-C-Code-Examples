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
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategy1() {
    printf("Executing strategy 1\n");
}

void strategy2() {
    printf("Executing strategy 2\n");
}

void strategy3() {
    printf("Executing strategy 3\n");
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Strategy* createStrategy1(int x) {
    if (x % 2 == 0) {
        return (Strategy*)strategy1;
    } else {
        return (Strategy*)strategy2;
    }
}

Strategy* createStrategy2(int x) {
    if (x % 2 == 0) {
        return (Strategy*)strategy3;
    } else {
        return (Strategy*)strategy1;
    }
}

Factory factory1 = {createStrategy1};
Factory factory2 = {createStrategy2};

int main() {
    srand(time(NULL));

    Factory *factory = factory1.createStrategy(rand() % 2) == (Strategy*)strategy1 ? &factory1 : &factory2;

    Strategy *strategy = factory->createStrategy(rand() % 2);
    strategy->execute();

    Singleton *singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    return 0;
}