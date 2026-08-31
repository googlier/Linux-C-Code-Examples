#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

// Concrete strategy 1
typedef struct ConcreteStrategy1 {
    Strategy strategy;
    void execute(int x) {
        printf("ConcreteStrategy1: %d\n", x * x);
    }
} ConcreteStrategy1;

// Concrete strategy 2
typedef struct ConcreteStrategy2 {
    Strategy strategy;
    void execute(int x) {
        printf("ConcreteStrategy2: %d\n", x + 10);
    }
} ConcreteStrategy2;

// Context
typedef struct Context {
    Strategy* strategy;
    void setStrategy(Strategy* s) {
        strategy = s;
    }
    void executeStrategy(int x) {
        strategy->execute(x);
    }
} Context;

int main() {
    srand(time(0));
    int x = rand() % 100;
    Context context;

    if (x % 2 == 0) {
        ConcreteStrategy1 cs1 = { { .execute = ConcreteStrategy1_execute } };
        context.setStrategy(&cs1.strategy);
    } else {
        ConcreteStrategy2 cs2 = { { .execute = ConcreteStrategy2_execute } };
        context.setStrategy(&cs2.strategy);
    }

    context.executeStrategy(x);
    return 0;
}