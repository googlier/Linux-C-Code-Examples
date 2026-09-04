#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern

// Define a context struct
typedef struct {
    void (*execute)(void);
} Context;

// Define a strategy interface
typedef struct {
    void (*execute)(void);
} Strategy;

// Concrete strategy 1
void strategy1(void) {
    printf("Executing strategy 1\n");
}

// Concrete strategy 2
void strategy2(void) {
    printf("Executing strategy 2\n");
}

// Set strategy in context
void setStrategy(Context *context, Strategy *strategy) {
    context->execute = strategy->execute;
}

int main() {
    srand(time(NULL));

    // Create context
    Context context;

    // Create strategies
    Strategy strategy1_obj = {strategy1};
    Strategy strategy2_obj = {strategy2};

    // Randomly choose a strategy
    int choice = rand() % 2;
    if (choice == 0) {
        setStrategy(&context, &strategy1_obj);
    } else {
        setStrategy(&context, &strategy2_obj);
    }

    // Execute strategy
    context.execute();

    return 0;
}