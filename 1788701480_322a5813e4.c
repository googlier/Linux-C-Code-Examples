#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100; // Random initial value
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1: %d * 2 = %d\n", value, value * 2);
}

void strategy2(int value) {
    printf("Strategy 2: %d + 10 = %d\n", value, value + 10);
}

void strategy3(int value) {
    printf("Strategy 3: %d - 5 = %d\n", value, value - 5);
}

// Context
typedef struct Context {
    Strategy* strategy;
    void (*setStrategy)(Context*, Strategy*);
    void (*executeStrategy)(Context*);
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute(context->strategy->value);
    }
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Context context;
    context.strategy = NULL;
    context.setStrategy = setStrategy;
    context.executeStrategy = executeStrategy;

    Strategy strategies[] = {strategy1, strategy2, strategy3};
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

    for (int i = 0; i < numStrategies; i++) {
        context.setStrategy(&context, &strategies[i]);
        context.executeStrategy(&context);
    }

    return 0;
}