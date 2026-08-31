#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int addOne(int x) {
    return x + 1;
}

int subtractOne(int x) {
    return x - 1;
}

int executeStrategy(Strategy *strategy, int x) {
    return strategy->execute(x);
}

int main() {
    srand(time(0));

    Strategy strategies[2] = {
        {addOne},
        {subtractOne}
    };

    int x = rand() % 100;
    int choice = rand() % 2;

    printf("Initial value: %d\n", x);
    printf("Selected operation: %d\n", choice);
    int result = executeStrategy(&strategies[choice], x);
    printf("Result: %d\n", result);

    return 0;
}