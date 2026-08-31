```c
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

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B with value: %d\n", value);
}

// Context Pattern
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int value) {
    context->strategy->execute(value);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton *singletonInstance = getInstance(randomValue);
    printf("Singleton instance value: %d\n", singletonInstance->value);

    Strategy strategyArray[2] = { {strategyA}, {strategyB} };
    Context context;
    setStrategy(&context, &strategyArray[rand() % 2]);

    executeStrategy(&context, randomValue);

    return 0;
}
```