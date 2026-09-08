#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int executeAdd(int a) {
    return getInstance()->data + a;
}

int executeSubtract(int a) {
    return getInstance()->data - a;
}

Strategy* createStrategy(char* strategyType) {
    if (strcmp(strategyType, "add") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = executeAdd;
        return strategy;
    } else if (strcmp(strategyType, "subtract") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = executeSubtract;
        return strategy;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Strategy Pattern Usage
    Strategy* strategy = createStrategy("add");
    printf("Result after adding 50: %d\n", strategy->execute(50));

    strategy = createStrategy("subtract");
    printf("Result after subtracting 30: %d\n", strategy->execute(30));

    free(singleton);
    free(strategy);

    return 0;
}