#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        instance.data = rand() % 100;
        instanceCount++;
        return &instance;
    }

    return NULL;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

void executeStrategy(Strategy* strategy) {
    if (strategy != NULL) {
        strategy->execute();
    }
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        printf("Singleton Data: %d\n", singleton->data);
    } else {
        printf("Singleton instance already created\n");
    }

    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    int choice = rand() % 2;
    if (choice == 0) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }

    executeStrategy(strategy);

    free(strategy);

    return 0;
}