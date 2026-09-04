#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 5

typedef struct {
    int data[MAX_OBJECTS];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.count < MAX_OBJECTS) {
        instance.data[instance.count++] = rand() % 100;
    }
    return &instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d\n", num);
}

void strategyB(int num) {
    printf("Strategy B: %d\n", num);
}

// Context
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int num) {
    if (context->strategy) {
        context->strategy->execute(num);
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: ");
    for (int i = 0; i < singleton->count; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");

    Strategy* strategies[] = {strategyA, strategyB};
    Context context;

    int choice = rand() % 2;
    setStrategy(&context, strategies[choice]);
    executeStrategy(&context, singleton->data[0]);

    return 0;
}