#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

typedef struct Context {
    Strategy* strategy;
} Context;

void strategy1(int x) {
    printf("Executing Strategy 1: %d * 2 = %d\n", x, x * 2);
}

void strategy2(int x) {
    printf("Executing Strategy 2: %d + 10 = %d\n", x, x + 10);
}

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int x) {
    context->strategy->execute(x);
}

int main() {
    srand(time(NULL));
    Context context;
    Strategy strategies[] = { { strategy1 }, { strategy2 } };

    int choice = rand() % 2;
    setStrategy(&context, &strategies[choice]);

    int number = rand() % 100;
    executeStrategy(&context, number);

    return 0;
}