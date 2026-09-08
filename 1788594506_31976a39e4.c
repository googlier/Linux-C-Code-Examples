#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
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
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

// Context Pattern
typedef struct Context {
    Strategy* strategy;
    int a;
    int b;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

int execute(Context* context) {
    return context->strategy->execute(context->a, context->b);
}

int main() {
    srand(time(NULL));

    // Create Singleton instance
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Create Strategies
    Strategy addStrategy = {add};
    Strategy subtractStrategy = {subtract};

    // Create Context and set strategies
    Context context1 = {&addStrategy, 10, 5};
    Context context2 = {&subtractStrategy, 10, 5};

    // Execute strategies
    printf("Add: %d\n", execute(&context1));
    printf("Subtract: %d\n", execute(&context2));

    return 0;
}