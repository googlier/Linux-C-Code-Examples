#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton *getInstance() {
    static Singleton instance;
    static int created = 0;

    if (created < MAX_INSTANCE) {
        instance.data = rand() % 100;
        created++;
    }

    return &instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    Singleton *singleton = getInstance();
    printf("Strategy A: %d\n", singleton->data);
}

void strategyB(void) {
    Singleton *singleton = getInstance();
    printf("Strategy B: %d\n", singleton->data * 2);
}

// Context Pattern
typedef struct Context {
    Strategy *strategy;
} Context;

void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context *context) {
    context->strategy->execute();
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategies[] = {strategyA, strategyB};
    Context context;

    setStrategy(&context, &strategies[rand() % 2]);
    executeStrategy(&context);

    return 0;
}