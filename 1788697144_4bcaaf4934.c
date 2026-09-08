#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy design pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategyA() {
    Singleton *instance = getInstance();
    printf("Executing Strategy A with data: %d\n", instance->data);
}

void strategyB() {
    Singleton *instance = getInstance();
    printf("Executing Strategy B with data: %d\n", instance->data);
}

Strategy* getStrategy(char *type) {
    Strategy *strategy = (Strategy*)malloc(sizeof(Strategy));
    if (strcmp(type, "A") == 0) {
        strategy->execute = strategyA;
    } else if (strcmp(type, "B") == 0) {
        strategy->execute = strategyB;
    } else {
        strategy->execute = NULL;
    }
    return strategy;
}

// Main function
int main() {
    srand(time(0));
    Strategy *strategy = getStrategy(rand() % 2 == 0 ? "A" : "B");
    if (strategy != NULL) {
        strategy->execute();
    } else {
        printf("Invalid strategy type\n");
    }
    return 0;
}