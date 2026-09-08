#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int add(int a) {
    return a + 5;
}

int multiply(int a) {
    return a * 5;
}

void setStrategy(Strategy *context, int (*strategy)(int)) {
    context->execute = strategy;
}

int strategyPatternDemo() {
    srand(time(0));
    Strategy context;
    int number = rand() % 100;

    if (number % 2 == 0) {
        setStrategy(&context, add);
    } else {
        setStrategy(&context, multiply);
    }

    int result = context.execute(number);
    printf("Number: %d, Result: %d\n", number, result);
    return result;
}

int main() {
    strategyPatternDemo();
    return 0;
}