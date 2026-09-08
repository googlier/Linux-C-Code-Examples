#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int value;
    int *array;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->value = 0;
        instance->array = (int*) malloc(ARRAY_SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance->array[i] = rand() % 100;
        }
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d + 5 = %d\n", num, num + 5);
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Factory* getFactory() {
    static Factory *factory = NULL;
    if (factory == NULL) {
        factory = (Factory*) malloc(sizeof(Factory));
        factory->createStrategy = (Strategy* (*)(int)) strategyA;
    }
    return factory;
}

int main() {
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("Array Element %d: %d\n", i, singleton->array[i]);
    }

    Factory* factory = getFactory();
    Strategy* strategy = factory->createStrategy(5);
    strategy->execute(10);

    free(singleton->array);
    free(singleton);
    free(factory);

    return 0;
}