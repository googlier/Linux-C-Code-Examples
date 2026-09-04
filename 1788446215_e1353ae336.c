#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Strategy pattern interface
typedef void (*Strategy)();

// Strategy implementations
void Strategy1() {
    printf("Executing Strategy 1\n");
}

void Strategy2() {
    printf("Executing Strategy 2\n");
}

// Context
typedef struct {
    Strategy strategy;
} Context;

void SetStrategy(Context *context, Strategy strategy) {
    context->strategy = strategy;
}

void ExecuteStrategy(Context *context) {
    if (context->strategy != NULL) {
        context->strategy();
    }
}

int main() {
    srand(time(NULL));
    Context context;

    int choice = rand() % 2;

    if (choice == 0) {
        SetStrategy(&context, Strategy1);
    } else {
        SetStrategy(&context, Strategy2);
    }

    ExecuteStrategy(&context);

    return 0;
}