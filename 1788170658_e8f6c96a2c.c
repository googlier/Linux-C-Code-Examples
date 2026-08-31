#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1
#define INSTANCE_ID 0

typedef struct Singleton {
    int id;
} Singleton;

static Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->id = INSTANCE_ID;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Executing Strategy A: %d\n", num * num);
}

void strategyB(int num) {
    printf("Executing Strategy B: %d\n", num * 2);
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void contextSetStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void contextExecute(Context* context, int num) {
    if (context->strategy != NULL) {
        context->strategy->execute(num);
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton ID: %d\n", singleton->id);

    Strategy strategies[MAX_INSTANCE];
    strategies[INSTANCE_ID].execute = strategyA;

    Context context;
    contextSetStrategy(&context, &strategies[INSTANCE_ID]);
    contextExecute(&context, rand() % 100);

    return 0;
}