#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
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
    void (*execute)(int);
} Strategy;

void executeMultiply2(int a) {
    printf("Result: %d\n", a * 2);
}

void executeAdd5(int a) {
    printf("Result: %d\n", a + 5);
}

// Context Pattern
typedef struct Context {
    Strategy* strategy;
    int value;
} Context;

void executeStrategy(Context* ctx) {
    ctx->strategy->execute(ctx->value);
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Strategy Pattern Usage
    Strategy multiply2Strategy = {executeMultiply2};
    Strategy add5Strategy = {executeAdd5};

    Context contextMultiply2 = {&multiply2Strategy, singletonInstance->value};
    Context contextAdd5 = {&add5Strategy, singletonInstance->value};

    executeStrategy(&contextMultiply2);
    executeStrategy(&contextAdd5);

    return 0;
}