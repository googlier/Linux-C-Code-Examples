#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int, int);
} Strategy;

void add(int a, int b) {
    printf("Add: %d + %d = %d\n", a, b, a + b);
}

void subtract(int a, int b) {
    printf("Subtract: %d - %d = %d\n", a, b, a - b);
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context, int a, int b) {
    context->strategy->execute(a, b);
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Strategy Usage
    Strategy addStrategy = {add};
    Strategy subtractStrategy = {subtract};

    Context context;
    setStrategy(&context, &addStrategy);
    executeStrategy(&context, 10, 5);

    setStrategy(&context, &subtractStrategy);
    executeStrategy(&context, 10, 5);

    return 0;
}