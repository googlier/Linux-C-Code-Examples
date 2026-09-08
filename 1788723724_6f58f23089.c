#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

Strategy strategies[] = { {strategyA}, {strategyB} };

// Context Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, int strategyIndex) {
    context->strategy = &strategies[strategyIndex];
}

void executeStrategy(Context* context) {
    context->strategy->execute();
}

int main() {
    srand(time(NULL));
    Context context;

    // Set random strategy
    int strategyIndex = rand() % 2;
    setStrategy(&context, strategyIndex);

    // Execute strategy
    executeStrategy(&context);

    // Get Singleton instance and print value
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    return 0;
}