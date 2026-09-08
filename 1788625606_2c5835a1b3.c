#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Strategy Pattern
typedef struct {
    int (*execute)(int);
} Strategy;

int execute_add(int a) {
    return a + 10;
}

int execute_subtract(int a) {
    return a - 10;
}

void set_strategy(Strategy *strategy, int (*func)(int)) {
    strategy->execute = func;
}

int apply_strategy(Strategy *strategy, int a) {
    return strategy->execute(a);
}

int main() {
    srand(time(NULL));

    Strategy strategy;
    int choice = rand() % 2;

    if (choice == 0) {
        set_strategy(&strategy, execute_add);
    } else {
        set_strategy(&strategy, execute_subtract);
    }

    int number = rand() % MAX;
    int result = apply_strategy(&strategy, number);

    printf("Number: %d\n", number);
    printf("Result: %d\n", result);

    return 0;
}