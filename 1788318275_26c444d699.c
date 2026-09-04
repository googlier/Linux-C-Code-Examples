#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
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

Strategy strategies[] = {strategy1, strategy2};
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    int strategyIndex = rand() % strategyCount;
    Strategy strategy = strategies[strategyIndex];
    strategy(singleton->data);

    return 0;
}