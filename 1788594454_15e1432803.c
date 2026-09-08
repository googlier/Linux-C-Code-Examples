#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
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
typedef struct {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing strategy A\n");
}

void strategyB(void) {
    printf("Executing strategy B\n");
}

Strategy* getStrategy(int choice) {
    Strategy* strategy;
    if (choice == 1) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    }
    return strategy;
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton data: %d\n", singletonInstance->data);

    Strategy* strategy = getStrategy(rand() % 2 + 1);
    strategy->execute();

    free(singletonInstance);
    free(strategy);

    return 0;
}