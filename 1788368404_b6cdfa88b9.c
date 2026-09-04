#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing strategy B with data: %d\n", data);
}

// Context Design Pattern
typedef struct Context {
    Strategy *strategy;
    int data;
} Context;

void contextSetStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

void contextExecute(Context *context) {
    if (context->strategy != NULL) {
        context->strategy->execute(context->data);
    }
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    // Strategy Usage
    Strategy strategyAInstance = {strategyA};
    Strategy strategyBInstance = {strategyB};

    Context context;
    context.data = singleton->data;

    // Changing strategy dynamically
    contextSetStrategy(&context, &strategyAInstance);
    contextExecute(&context);

    contextSetStrategy(&context, &strategyBInstance);
    contextExecute(&context);

    return 0;
}