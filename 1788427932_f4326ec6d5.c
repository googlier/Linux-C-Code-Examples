#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Strategy pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategy1(int num) {
    return num * 2;
}

int strategy2(int num) {
    return num + 10;
}

int strategy3(int num) {
    return num - 5;
}

Strategy strategies[] = {strategy1, strategy2, strategy3};
int strategy_count = sizeof(strategies) / sizeof(strategies[0]);

// Context pattern
typedef struct Context {
    Strategy* strategy;
} Context;

void set_strategy(Context* context, int index) {
    if (index >= 0 && index < strategy_count) {
        context->strategy = &strategies[index];
    } else {
        context->strategy = NULL;
    }
}

int execute_strategy(Context* context, int num) {
    if (context->strategy) {
        return context->strategy->execute(num);
    } else {
        return num;
    }
}

int main() {
    srand(time(NULL));
    int num = rand() % 100;
    Context context;

    // Randomly select a strategy
    int strategy_index = rand() % strategy_count;
    set_strategy(&context, strategy_index);

    int result = execute_strategy(&context, num);
    printf("Original number: %d\n", num);
    printf("Result after applying strategy: %d\n", result);

    return 0;
}