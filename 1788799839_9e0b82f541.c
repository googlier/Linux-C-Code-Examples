#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % 100;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

typedef struct Context {
    Strategy* strategy;
} Context;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    }
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Context context;
    Strategy strategies[2] = {{strategyA}, {strategyB}};
    int randomStrategy = rand() % 2;

    setStrategy(&context, &strategies[randomStrategy]);
    executeStrategy(&context);

    return 0;
}