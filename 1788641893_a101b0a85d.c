#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*generateRandomValue)();
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.generateRandomValue == NULL) {
        srand(time(NULL));
        instance.generateRandomValue = &generateRandomValue;
        instance.value = (*instance.generateRandomValue)();
    }
    return &instance;
}

int generateRandomValue() {
    return rand() % 100;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void executeStrategyA(Strategy *strategy) {
    printf("Executing Strategy A\n");
}

void executeStrategyB(Strategy *strategy) {
    printf("Executing Strategy B\n");
}

// Context Design Pattern
typedef struct {
    Strategy *strategy;
    void (*setStrategy)(Strategy*);
    void (*runStrategy)();
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void runStrategy(Context *context) {
    if (context->strategy) {
        context->strategy->execute();
    }
}

int main() {
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[] = { {executeStrategyA}, {executeStrategyB} };
    Context context = {NULL, setStrategy, runStrategy};

    for (int i = 0; i < 2; i++) {
        setStrategy(&context, &strategies[i]);
        runStrategy(&context);
    }

    return 0;
}