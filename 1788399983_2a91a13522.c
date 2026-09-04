#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

// Strategy Interface
typedef struct Strategy {
    void (*execute)(const char*);
} Strategy;

// Concrete Strategy A
typedef struct ConcreteStrategyA {
    Strategy strategy;
    char* prefix;
} ConcreteStrategyA;

void executeA(const char* message) {
    printf("Strategy A: %s\n", message);
}

ConcreteStrategyA* createConcreteStrategyA(const char* prefix) {
    ConcreteStrategyA* strategyA = (ConcreteStrategyA*)malloc(sizeof(ConcreteStrategyA));
    strategyA->strategy.execute = executeA;
    strategyA->prefix = strdup(prefix);
    return strategyA;
}

// Concrete Strategy B
typedef struct ConcreteStrategyB {
    Strategy strategy;
    char* suffix;
} ConcreteStrategyB;

void executeB(const char* message) {
    printf("Strategy B: %s\n", message);
}

ConcreteStrategyB* createConcreteStrategyB(const char* suffix) {
    ConcreteStrategyB* strategyB = (ConcreteStrategyB*)malloc(sizeof(ConcreteStrategyB));
    strategyB->strategy.execute = executeB;
    strategyB->suffix = strdup(suffix);
    return strategyB;
}

// Context
typedef struct Context {
    Strategy* strategy;
    char* message;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void setMessage(Context* context, const char* message) {
    context->message = strdup(message);
}

void contextExecute(Context* context) {
    if (context->strategy != NULL) {
        context->strategy->execute(context->message);
    } else {
        printf("No strategy set\n");
    }
}

void freeContext(Context* context) {
    if (context->message != NULL) {
        free(context->message);
    }
    if (context->strategy != NULL) {
        if (strcmp(((ConcreteStrategyA*)context->strategy)->prefix, "A") == 0) {
            free(((ConcreteStrategyA*)context->strategy)->prefix);
        } else if (strcmp(((ConcreteStrategyB*)context->strategy)->suffix, "B") == 0) {
            free(((ConcreteStrategyB*)context->strategy)->suffix);
        }
        free(context->strategy);
    }
    free(context);
}

int main() {
    Context* context = (Context*)malloc(sizeof(Context));
    context->strategy = NULL;
    context->message = NULL;

    ConcreteStrategyA* strategyA = createConcreteStrategyA("A");
    ConcreteStrategyB* strategyB = createConcreteStrategyB("B");

    setStrategy(context, (Strategy*)strategyA);
    setMessage(context, "Hello");
    contextExecute(context);

    setStrategy(context, (Strategy*)strategyB);
    setMessage(context, "World");
    contextExecute(context);

    freeContext(context);
    free(strategyA);
    free(strategyB);

    return 0;
}