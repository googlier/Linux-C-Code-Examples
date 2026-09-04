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
    static int instance_count = 0;

    if (instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->id = rand() % 100;
        instance_count++;
    }

    return instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A executed with data: %d\n", data);
}

void strategyB(int data) {
    printf("Strategy B executed with data: %d\n", data);
}

Strategy* createStrategy(char* type) {
    if (strcmp(type, "A") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
        return strategy;
    } else if (strcmp(type, "B") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
        return strategy;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Create Singleton instance
    Singleton* singleton = getInstance();
    printf("Singleton ID: %d\n", singleton->id);

    // Create Strategy
    Strategy* strategy = createStrategy("A");
    strategy->execute(42);

    // Free resources
    free(singleton);
    free(strategy);

    return 0;
}