#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Strategy A: %d\n", x);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x);
}

// Context Class
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int x) {
    if (context->strategy != NULL) {
        context->strategy->execute(x);
    }
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Strategy* strategy;
    if (choice == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    }

    Context context;
    setStrategy(&context, strategy);

    int input;
    printf("Enter a number: ");
    scanf("%d", &input);

    executeStrategy(&context, input);

    free(strategy);

    return 0;
}