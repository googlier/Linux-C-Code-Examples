#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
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
    printf("Strategy 1 executed with data: %d\n", data);
}

void strategy2(int data) {
    printf("Strategy 2 executed with data: %d\n", data);
}

void context(Strategy* strategy, int data) {
    strategy->execute(data);
}

int main() {
    srand(time(NULL));
    int data = rand() % 100;

    Singleton* singletonInstance = getInstance(data);
    printf("Singleton data: %d\n", singletonInstance->data);

    Strategy* strategies[] = { (Strategy*)&strategy1, (Strategy*)&strategy2 };
    int strategyIndex = rand() % 2;

    context(strategies[strategyIndex], data);

    return 0;
}