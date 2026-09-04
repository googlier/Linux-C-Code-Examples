#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
typedef struct {
    void (*execute)(int);
} Strategy;

void execute_add(int a) {
    printf("%d + 10 = %d\n", a, a + 10);
}

void execute_subtract(int a) {
    printf("%d - 5 = %d\n", a, a - 5);
}

Strategy* create_add_strategy() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = execute_add;
    return strategy;
}

Strategy* create_subtract_strategy() {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    strategy->execute = execute_subtract;
    return strategy;
}

void apply_strategy(Strategy* strategy, int a) {
    strategy->execute(a);
}

int main() {
    srand(time(0));
    int number = rand() % 100;
    int choice = rand() % 2;

    Strategy* strategy;
    if (choice == 0) {
        strategy = create_add_strategy();
    } else {
        strategy = create_subtract_strategy();
    }

    apply_strategy(strategy, number);

    free(strategy);
    return 0;
}