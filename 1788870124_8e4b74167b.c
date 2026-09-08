#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void executeA() {
    printf("Executing Strategy A\n");
}

void executeB() {
    printf("Executing Strategy B\n");
}

// Context Pattern
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute();
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton* singleton = getSingleton();
    printf("Singleton Data: %d\n", singleton->data);

    // Strategy Usage
    Strategy strategyA = {executeA};
    Strategy strategyB = {executeB};

    Context context;
    setStrategy(&context, &strategyA);
    executeStrategy(&context);

    setStrategy(&context, &strategyB);
    executeStrategy(&context);

    return 0;
}