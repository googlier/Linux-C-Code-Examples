#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

static Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        instance->value = rand() % 100; // Initialize with a random value
    }
    return instance;
}

// Strategy Pattern Implementation
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeAdd(int x) {
    Singleton* singleton = getInstance();
    singleton->value += x;
    printf("Added %d, new value: %d\n", x, singleton->value);
}

void executeSubtract(int x) {
    Singleton* singleton = getInstance();
    singleton->value -= x;
    printf("Subtracted %d, new value: %d\n", x, singleton->value);
}

Strategy* strategyAdd = {executeAdd};
Strategy* strategySubtract = {executeSubtract};

int main() {
    srand(time(NULL)); // Seed for random number generation

    Strategy* currentStrategy = strategyAdd;
    currentStrategy->execute(rand() % 10); // Perform random operation

    currentStrategy = strategySubtract;
    currentStrategy->execute(rand() % 10); // Perform random operation

    return 0;
}