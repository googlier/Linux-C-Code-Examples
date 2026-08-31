#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void add(int a) {
    Singleton* singleton = getInstance();
    singleton->value += a;
}

void subtract(int a) {
    Singleton* singleton = getInstance();
    singleton->value -= a;
}

Strategy strategies[] = { {add}, {subtract} };

// Context
typedef struct {
    Strategy* strategy;
    int value;
} Context;

void executeStrategy(Context* context, int choice, int a) {
    context->strategy = &strategies[choice];
    context->strategy->execute(a);
}

// Main
int main() {
    srand(time(NULL));

    Context context;
    executeStrategy(&context, rand() % 2, rand() % 50);

    Singleton* singleton = getInstance();
    printf("Result: %d\n", singleton->value);

    return 0;
}