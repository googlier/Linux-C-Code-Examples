#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton *singletonInstance = NULL;

Singleton* getInstance() {
    if (singletonInstance == NULL && singletonInstance < MAX_INSTANCES) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->data = rand() % 100;
    }
    return singletonInstance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Strategy A: Data doubled = %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: Data incremented by 10 = %d\n", data + 10);
}

void executeStrategy(Strategy *strategy, int data) {
    strategy->execute(data);
}

int main() {
    srand(time(0));

    Singleton *instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);

    Strategy strategies[2] = { { strategyA }, { strategyB } };
    int randomStrategy = rand() % 2;

    executeStrategy(&strategies[randomStrategy], instance->data);

    return 0;
}