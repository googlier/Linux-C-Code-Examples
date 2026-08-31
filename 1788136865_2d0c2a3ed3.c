```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % MAX_VALUE;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategyA(int value) {
    return value * 2;
}

int strategyB(int value) {
    return value + 10;
}

void setStrategy(Strategy* s, int (*execute)(int)) {
    s->execute = execute;
}

// Problem: Generate a random number and apply a strategy to it

int main() {
    srand(time(NULL));
    int randomValue = rand() % MAX_VALUE;
    printf("Random Value: %d\n", randomValue);

    Strategy strategy;
    setStrategy(&strategy, strategyA); // Change strategyA to strategyB to see different results
    int result = strategy.execute(randomValue);
    printf("Result: %d\n", result);

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    return 0;
}
```