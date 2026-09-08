#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void StrategyA(int value) {
    printf("Strategy A: Value doubled = %d\n", value * 2);
}

void StrategyB(int value) {
    printf("Strategy B: Value tripled = %d\n", value * 3);
}

// Context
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
    struct Singleton *singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Strategy strategies[] = {StrategyA, StrategyB};
    Context context = {strategies[rand() % 2], singleton->value};
    executeStrategy(&context);

    return 0;
}