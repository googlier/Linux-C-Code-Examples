#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Interface
typedef struct Strategy {
    void (*execute)();
} Strategy;

// Concrete Strategy: OperationA
void operationA() {
    printf("Executing operation A\n");
}

// Concrete Strategy: OperationB
void operationB() {
    printf("Executing operation B\n");
}

// Context
typedef struct Context {
    Strategy *strategy;
} Context;

// Set strategy at runtime
void setStrategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

// Execute strategy
void executeStrategy(Context *context) {
    if (context->strategy != NULL) {
        context->strategy->execute();
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    Context context;
    Strategy strategyA = {operationA};
    Strategy strategyB = {operationB};

    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        setStrategy(&context, &strategyA);
    } else {
        setStrategy(&context, &strategyB);
    }

    executeStrategy(&context);

    return 0;
}