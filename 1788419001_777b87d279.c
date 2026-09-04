#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton* instance;
};

struct Singleton* getInstance(int value) {
    static struct Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = value;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B with value: %d\n", value);
}

// Context Design Pattern
struct Context {
    Strategy* strategy;
};

void setStrategy(struct Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(struct Context* context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    struct Singleton* singleton = getInstance(randomValue);
    printf("Singleton value: %d\n", singleton->value);

    Strategy strategies[] = {strategyA, strategyB};
    int randomStrategyIndex = rand() % 2;
    Strategy* randomStrategy = strategies[randomStrategyIndex];

    struct Context context;
    setStrategy(&context, randomStrategy);
    executeStrategy(&context, randomValue);

    return 0;
}