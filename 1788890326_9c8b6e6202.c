#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instance[instanceCount].instance = instance;
        instanceCount++;
    }
    return instance[0].instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void executeB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

Strategy strategies[] = {executeA, executeB};

void executeStrategy(int strategyIndex, int data) {
    strategies[strategyIndex](data);
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    singleton->data = rand() % 100;

    int strategyIndex = rand() % 2;
    executeStrategy(strategyIndex, singleton->data);

    return 0;
}