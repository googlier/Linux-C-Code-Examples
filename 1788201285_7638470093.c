#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instance_count = 0;

    if (instance_count < MAX_INSTANCES) {
        instance_count++;
        instance.data = rand() % 100;
        return &instance;
    } else {
        return NULL;
    }
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void executeStrategy(Strategy* strategy) {
    if (strategy != NULL) {
        strategy->execute();
    }
}

// Context Design Pattern
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    if (context != NULL) {
        context->strategy = strategy;
    }
}

// Concrete Strategy A
void executeA() {
    printf("Executing Strategy A\n");
}

// Concrete Strategy B
void executeB() {
    printf("Executing Strategy B\n");
}

int main() {
    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        printf("Singleton data: %d\n", singleton->data);
    }

    Strategy strategyA = {executeA};
    Strategy strategyB = {executeB};

    Context contextA;
    Context contextB;

    setStrategy(&contextA, &strategyA);
    setStrategy(&contextB, &strategyB);

    executeStrategy(&contextA.strategy);
    executeStrategy(&contextB.strategy);

    return 0;
}