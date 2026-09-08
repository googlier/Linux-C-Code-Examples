#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1 executed with value: %d\n", value);
}

void strategy2(int value) {
    printf("Strategy 2 executed with value: %d\n", value);
}

// Context Design Pattern
typedef struct Context {
    Strategy *strategy;
    int value;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    context->strategy->execute(context->value);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton *singletonInstance = getInstance(randomValue);
    printf("Singleton value: %d\n", singletonInstance->value);

    Strategy strategyArray[] = { {strategy1}, {strategy2} };
    int strategyIndex = rand() % 2;

    Context context;
    context.value = randomValue;
    setStrategy(&context, &strategyArray[strategyIndex]);
    executeStrategy(&context);

    return 0;
}