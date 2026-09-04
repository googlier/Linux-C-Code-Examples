#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

// Context class
typedef struct Context {
    Strategy* strategy;
    void setStrategy(Strategy* strategy) {
        this->strategy = strategy;
    }
    void executeStrategy() {
        strategy->execute();
    }
} Context;

int main() {
    srand(time(NULL));

    Context context;

    // Randomly select a strategy
    if (rand() % 2 == 0) {
        context.setStrategy((Strategy*)&strategyA);
    } else {
        context.setStrategy((Strategy*)&strategyB);
    }

    // Execute the selected strategy
    context.executeStrategy();

    // Singleton usage
    Singleton* instance = getInstance();
    instance->data = 42;
    printf("Singleton data: %d\n", instance->data);

    return 0;
}