#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Executing strategy 1 with value: %d\n", value);
}

void strategy2(int value) {
    printf("Executing strategy 2 with value: %d\n", value);
}

void strategy3(int value) {
    printf("Executing strategy 3 with value: %d\n", value);
}

// Context Pattern
typedef struct Context {
    Strategy *strategy;
    int value;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    if (context->strategy != NULL) {
        context->strategy->execute(context->value);
    }
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance(42);
    printf("Singleton Data: %d\n", singleton->data);

    Strategy *strategies[] = {strategy1, strategy2, strategy3};
    int randomStrategy = rand() % 3;

    Context context;
    context.value = 100;

    setStrategy(&context, strategies[randomStrategy]);
    executeStrategy(&context);

    return 0;
}