#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(void);
} Strategy;

void strategy1() {
    printf("Executing Strategy 1\n");
}

void strategy2() {
    printf("Executing Strategy 2\n");
}

Strategy strategies[2] = {strategy1, strategy2};

// Context Class
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, int choice) {
    if (choice == 1) {
        context->strategy = &strategies[0];
    } else if (choice == 2) {
        context->strategy = &strategies[1];
    }
}

void executeStrategy(Context* context) {
    context->strategy->execute();
}

int main() {
    srand(time(NULL));

    Context context;
    context.strategy = NULL;

    Singleton* singleton = getInstance();
    printf("Singleton Instance: %d\n", singleton->instance);

    int choice = rand() % 2 + 1;
    setStrategy(&context, choice);
    executeStrategy(&context);

    return 0;
}