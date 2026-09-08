#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instances[count].data = rand() % 100;
        count++;
        return &instances[0];
    } else {
        return NULL;
    }
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategyA() {
    Singleton* instance = getInstance();
    printf("Executing Strategy A with data: %d\n", instance->data);
}

void strategyB() {
    Singleton* instance = getInstance();
    printf("Executing Strategy B with data: %d\n", instance->data);
}

void executeStrategy(Strategy* strategy) {
    strategy->execute();
}

int main() {
    srand(time(NULL));

    Strategy strategies[] = { { strategyA }, { strategyB } };
    int choice = rand() % 2;

    executeStrategy(&strategies[choice]);

    return 0;
}