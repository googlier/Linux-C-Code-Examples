#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Pattern
typedef struct Singleton {
    char* data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (char*)malloc(100);
        strcpy(instance->data, "Singleton Instance");
    }
    return instance;
}

void destroyInstance() {
    Singleton* instance = getInstance();
    free(instance->data);
    free(instance);
}

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

// Context Pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context) {
    context->strategy->execute();
}

int main() {
    Context context;
    Strategy strategyAObj = {strategyA};
    Strategy strategyBObj = {strategyB};

    setStrategy(&context, &strategyAObj);
    executeStrategy(&context);

    setStrategy(&context, &strategyBObj);
    executeStrategy(&context);

    destroyInstance();

    return 0;
}