#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d * 3 = %d\n", num, num * 3);
}

// Context
typedef struct Context {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int num) {
    if (context->strategy != NULL) {
        context->strategy->execute(num);
    }
}

int main() {
    srand(time(NULL));
    int num = rand() % 100;
    Context context;
    Strategy* strategy = rand() % 2 == 0 ? (Strategy*)&strategyA : (Strategy*)&strategyB;
    setStrategy(&context, strategy);
    executeStrategy(&context, num);
    return 0;
}