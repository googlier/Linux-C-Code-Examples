#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategy1() {
    printf("Executing Strategy 1\n");
}

void strategy2() {
    printf("Executing Strategy 2\n");
}

void strategy3() {
    printf("Executing Strategy 3\n");
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute();
}

int main() {
    srand(time(NULL));
    
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);
    
    Strategy* strategies[] = {strategy1, strategy2, strategy3};
    int randomIndex = rand() % 3;
    
    Context context;
    setStrategy(&context, strategies[randomIndex]);
    executeStrategy(&context);
    
    return 0;
}