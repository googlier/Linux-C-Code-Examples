#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Executing strategy 1 with data: %d\n", data);
}

void strategy2(int data) {
    printf("Executing strategy 2 with data: %d\n", data);
}

void executeStrategy(Strategy* strategy, int data) {
    strategy->execute(data);
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance(randomData);
    printf("Singleton data: %d\n", singletonInstance->data);

    // Strategy Pattern Usage
    Strategy strategies[] = { {strategy1}, {strategy2} };
    int strategyIndex = rand() % MAX_INSTANCE;
    executeStrategy(&strategies[strategyIndex], randomData);

    return 0;
}