#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

void freeInstance() {
    free(getInstance(0));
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

void setStrategy(Strategy* strategy, int (*operation)(int, int)) {
    strategy->execute = operation;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singleton = getInstance(rand());
    printf("Singleton Data: %d\n", singleton->data);

    // Strategy Pattern Usage
    Strategy strategy;
    setStrategy(&strategy, add);
    printf("Addition: %d\n", strategy.execute(rand(), rand()));

    setStrategy(&strategy, subtract);
    printf("Subtraction: %d\n", strategy.execute(rand(), rand()));

    freeInstance();

    return 0;
}