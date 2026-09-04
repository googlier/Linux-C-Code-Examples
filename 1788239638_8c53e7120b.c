#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Strategy pattern
typedef struct Strategy {
    void (*execute)(int*);
} Strategy;

void strategy1(int* array) {
    for(int i=0; i<MAX_SIZE; i++) {
        array[i] = i*i;
    }
}

void strategy2(int* array) {
    for(int i=0; i<MAX_SIZE; i++) {
        array[i] = i*2;
    }
}

// Context
typedef struct Context {
    Strategy* strategy;
    int array[MAX_SIZE];
} Context;

void set_strategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void execute_strategy(Context* context) {
    context->strategy->execute(context->array);
}

int main() {
    Context context;
    srand(time(NULL));

    // Randomly select a strategy
    if(rand() % 2 == 0) {
        set_strategy(&context, (Strategy*)&strategy1);
    } else {
        set_strategy(&context, (Strategy*)&strategy2);
    }

    execute_strategy(&context);

    // Print the result
    for(int i=0; i<MAX_SIZE; i++) {
        printf("%d ", context.array[i]);
    }

    return 0;
}