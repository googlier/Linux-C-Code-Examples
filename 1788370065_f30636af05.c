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
        instance->instance = instance;
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Strategy A: %d * 2 = %d\n", x, x * 2);
}

void strategyB(int x) {
    printf("Strategy B: %d + 10 = %d\n", x, x + 10);
}

void setStrategy(Strategy *strategy, int choice) {
    if (choice == 1) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategy;
    int choice = rand() % 2 + 1;
    setStrategy(&strategy, choice);
    strategy.execute(singleton->data);

    free(singleton);

    return 0;
}