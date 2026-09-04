#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct {
    int instance_count;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance) {
            instance->instance_count = 0;
        }
    }
    instance->instance_count++;
    return instance;
}

// Strategy Design Pattern
typedef void (*StrategyFunction)(int);

typedef struct {
    StrategyFunction strategy;
} StrategyContext;

void strategyA(int num) {
    printf("Strategy A: %d\n", num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d\n", num + 10);
}

void setStrategy(StrategyContext* context, StrategyFunction strategy) {
    context->strategy = strategy;
}

void executeStrategy(StrategyContext* context, int num) {
    context->strategy(num);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* instance = getSingletonInstance();
    printf("Singleton instance count: %d\n", instance->instance_count);

    // Strategy Pattern Usage
    StrategyContext context;
    StrategyFunction strategies[] = {strategyA, strategyB};
    int randomStrategy = rand() % 2;

    setStrategy(&context, strategies[randomStrategy]);
    executeStrategy(&context, 5);

    return 0;
}