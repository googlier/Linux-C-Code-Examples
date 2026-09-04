#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A executed with value: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B executed with value: %d\n", value);
}

int main() {
    srand(time(NULL));

    // Randomly choose a strategy
    Strategy* strategy;
    int choice = rand() % 2;
    if (choice == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    }

    // Get singleton instance and set data
    Singleton* instance = getInstance();
    instance->data = rand() % 100;

    // Execute strategy with singleton data
    if (strategy != NULL) {
        strategy->execute(instance->data);
    }

    // Clean up
    free(strategy);

    return 0;
}