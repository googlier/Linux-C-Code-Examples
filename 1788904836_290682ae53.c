#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int id;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->id = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    free(getInstance());
    getInstance() = NULL;
}

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = { { strategyA }, { strategyB } };

void executeStrategy(int index) {
    if (index >= 0 && index < sizeof(strategies) / sizeof(strategies[0])) {
        strategies[index].execute();
    } else {
        printf("Invalid strategy index\n");
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton ID: %d\n", singleton->id);

    int strategyIndex = rand() % 2;
    executeStrategy(strategyIndex);

    freeInstance();

    return 0;
}