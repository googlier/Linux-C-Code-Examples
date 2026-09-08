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

void strategyA(int data) {
    printf("Strategy A: %d * 2 = %d\n", data, data * 2);
}

void strategyB(int data) {
    printf("Strategy B: %d + 10 = %d\n", data, data + 10);
}

void setStrategy(Strategy *strategy, void (*func)(int)) {
    strategy->execute = func;
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategy;
    setStrategy(&strategy, strategyA);
    strategy.execute(singleton->data);

    setStrategy(&strategy, strategyB);
    strategy.execute(singleton->data);

    return 0;
}