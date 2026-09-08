#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instance_count = 0;

    if (instance_count < MAX_INSTANCES) {
        instance.data = rand() % 100;
        instance_count++;
    }

    return &instance;
}

// Strategy Design Pattern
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
    strategy->execute();
}

int main() {
    srand(time(0));

    // Singleton Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Strategy Usage
    Strategy* strategies[2] = { (Strategy*)strategyA, (Strategy*)strategyB };
    int choice = rand() % 2;
    executeStrategy(&strategies[choice]);

    return 0;
}