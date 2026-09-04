#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct strategy_t {
    int (*execute)(int, int);
} strategy_t;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

strategy_t* create_add_strategy() {
    strategy_t* strategy = malloc(sizeof(strategy_t));
    strategy->execute = add;
    return strategy;
}

strategy_t* create_subtract_strategy() {
    strategy_t* strategy = malloc(sizeof(strategy_t));
    strategy->execute = subtract;
    return strategy;
}

void destroy_strategy(strategy_t* strategy) {
    free(strategy);
}

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    int choice = rand() % 2;

    strategy_t* strategy;
    if (choice == 0) {
        strategy = create_add_strategy();
    } else {
        strategy = create_subtract_strategy();
    }

    int result = strategy->execute(a, b);
    printf("Result: %d\n", result);

    destroy_strategy(strategy);

    return 0;
}