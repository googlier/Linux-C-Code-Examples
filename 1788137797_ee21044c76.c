```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

static Singleton* instances[MAX_INSTANCES] = {NULL};

Singleton* getInstance(int data) {
    if (instances[0] == NULL) {
        instances[0] = (Singleton*)malloc(sizeof(Singleton));
        instances[0]->data = data;
    }
    return instances[0];
}

void freeInstance() {
    if (instances[0] != NULL) {
        free(instances[0]);
        instances[0] = NULL;
    }
}

// Strategy design pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

Strategy strategies[] = {strategyA, strategyB};

// Context class
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, int index) {
    context->strategy = &strategies[index % 2];
}

void executeStrategy(Context* context) {
    context->strategy->execute();
}

int main() {
    srand(time(0));

    // Singleton usage
    int data = rand() % 100;
    Singleton* singletonInstance = getInstance(data);
    printf("Singleton data: %d\n", singletonInstance->data);
    freeInstance();

    // Strategy usage
    Context context;
    setStrategy(&context, rand() % 2);
    executeStrategy(&context);

    return 0;
}
```