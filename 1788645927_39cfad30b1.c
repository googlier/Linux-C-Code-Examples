#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy interface
typedef struct {
    void (*execute)(int);
} Strategy;

// Concrete strategy: Add
void add(int num) {
    printf("Added: %d\n", num);
}

// Concrete strategy: Subtract
void subtract(int num) {
    printf("Subtracted: %d\n", num);
}

// Context struct
typedef struct {
    Strategy *strategy;
    int value;
} Context;

// Set strategy in context
void set_strategy(Context *context, Strategy *strategy) {
    context->strategy = strategy;
}

// Execute strategy
void execute_strategy(Context *context, int num) {
    context->strategy->execute(num);
}

int main() {
    srand(time(NULL));
    Context context;
    context.value = 10;

    Strategy strategies[] = {{add}, {subtract}};
    int strategy_index = rand() % 2;

    set_strategy(&context, &strategies[strategy_index]);
    execute_strategy(&context, 5);

    return 0;
}