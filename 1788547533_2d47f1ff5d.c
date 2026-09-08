#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* getSingleton() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance_count = 1;
    } else {
        instance->instance_count++;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategyA(int x) {
    return x * x;
}

int strategyB(int x) {
    return x + 10;
}

void setStrategy(Strategy* strategy, int (*func)(int)) {
    strategy->execute = func;
}

int main() {
    srand(time(NULL));

    // Using Singleton Pattern
    Singleton* singletonInstance = getSingleton();
    printf("Singleton instance data: %d\n", singletonInstance->data);

    // Using Strategy Pattern
    Strategy strategy;
    setStrategy(&strategy, strategyA);
    int input = rand() % 10;
    printf("Using Strategy A: %d\n", strategy.execute(input));

    setStrategy(&strategy, strategyB);
    printf("Using Strategy B: %d\n", strategy.execute(input));

    return 0;
}