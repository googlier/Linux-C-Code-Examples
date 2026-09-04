#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void setStrategy(Strategy* strategy, int (*func)(int, int)) {
    strategy->execute = func;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Strategy Pattern
    Strategy strategy;
    setStrategy(&strategy, add);
    printf("Addition: %d\n", strategy.execute(10, 5));

    setStrategy(&strategy, subtract);
    printf("Subtraction: %d\n", strategy.execute(10, 5));

    return 0;
}