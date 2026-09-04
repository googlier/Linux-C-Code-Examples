#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

// Concrete strategy 1
typedef struct ConcreteStrategy1 {
    Strategy strategy;
} ConcreteStrategy1;

void ConcreteStrategy1_execute(Strategy *self) {
    printf("Executing ConcreteStrategy1\n");
}

// Concrete strategy 2
typedef struct ConcreteStrategy2 {
    Strategy strategy;
} ConcreteStrategy2;

void ConcreteStrategy2_execute(Strategy *self) {
    printf("Executing ConcreteStrategy2\n");
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

void Context_set_strategy(Context *self, Strategy *strategy) {
    self->strategy = strategy;
}

void Context_execute_strategy(Context *self) {
    self->strategy->execute(self->strategy);
}

int main() {
    srand(time(NULL));

    Context context;
    Strategy *strategy;

    int choice = rand() % 2; // Randomly choose strategy

    if (choice == 0) {
        ConcreteStrategy1 *concrete_strategy1 = (ConcreteStrategy1 *)malloc(sizeof(ConcreteStrategy1));
        concrete_strategy1->strategy.execute = ConcreteStrategy1_execute;
        strategy = (Strategy *)concrete_strategy1;
    } else {
        ConcreteStrategy2 *concrete_strategy2 = (ConcreteStrategy2 *)malloc(sizeof(ConcreteStrategy2));
        concrete_strategy2->strategy.execute = ConcreteStrategy2_execute;
        strategy = (Strategy *)concrete_strategy2;
    }

    Context_set_strategy(&context, strategy);
    Context_execute_strategy(&context);

    free(strategy);

    return 0;
}