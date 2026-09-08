#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing strategy B with data: %d\n", data);
}

Strategy strategies[] = { {strategyA}, {strategyB} };
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

// Context Pattern
typedef struct Context {
    Strategy *strategy;
    int data;
} Context;

void executeStrategy(Context *context) {
    context->strategy->execute(context->data);
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Context context;
    context.data = singleton->data;
    context.strategy = &strategies[rand() % strategyCount];

    executeStrategy(&context);

    return 0;
}