#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)(int, int);
} Strategy;

// Concrete strategy for addition
typedef struct AdditionStrategy {
    Strategy strategy;
    int (*add)(int, int);
} AdditionStrategy;

void AdditionStrategy_execute(Strategy* strategy, int a, int b) {
    AdditionStrategy* addStrategy = (AdditionStrategy*)strategy;
    printf("Result: %d\n", addStrategy->add(a, b));
}

int AdditionStrategy_add(int a, int b) {
    return a + b;
}

// Concrete strategy for subtraction
typedef struct SubtractionStrategy {
    Strategy strategy;
    int (*subtract)(int, int);
} SubtractionStrategy;

void SubtractionStrategy_execute(Strategy* strategy, int a, int b) {
    SubtractionStrategy* subStrategy = (SubtractionStrategy*)strategy;
    printf("Result: %d\n", subStrategy->subtract(a, b));
}

int SubtractionStrategy_subtract(int a, int b) {
    return a - b;
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void Context_setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void Context_execute(Context* context, int a, int b) {
    context->strategy->execute(context->strategy, a, b);
}

int main() {
    srand(time(0));
    int a = rand() % 100;
    int b = rand() % 100;
    int choice = rand() % 2; // 0 for addition, 1 for subtraction

    Context context;
    Strategy* strategy;

    if (choice == 0) {
        AdditionStrategy additionStrategy = {{{(void (*)(Strategy*, int, int))AdditionStrategy_execute}, AdditionStrategy_add}};
        strategy = (Strategy*)&additionStrategy;
    } else {
        SubtractionStrategy subtractionStrategy = {{{(void (*)(Strategy*, int, int))SubtractionStrategy_execute}, SubtractionStrategy_subtract}};
        strategy = (Strategy*)&subtractionStrategy;
    }

    Context_setStrategy(&context, strategy);
    Context_execute(&context, a, b);

    return 0;
}