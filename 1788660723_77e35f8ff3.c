#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int init = 0;
    if (!init) {
        instance.value = rand();
        init = 1;
    }
    return &instance;
}

// Factory design pattern
typedef struct {
    void (*create)(int*);
} Factory;

void createSingleton(int* value) {
    Singleton* instance = getInstance();
    *value = instance->value;
}

// Strategy design pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

int main() {
    srand(time(0));
    int value;

    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->create = createSingleton;
    factory->create(&value);

    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (value % 2 == 0) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }

    strategy->execute(value);

    free(factory);
    free(strategy);

    return 0;
}