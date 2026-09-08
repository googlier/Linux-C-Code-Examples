#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    if (b != 0) {
        return a / b;
    } else {
        return 0; // Error handling for division by zero
    }
}

void set_strategy(Strategy *strategy, int operation) {
    switch(operation) {
        case 1:
            strategy->execute = add;
            break;
        case 2:
            strategy->execute = subtract;
            break;
        case 3:
            strategy->execute = multiply;
            break;
        case 4:
            strategy->execute = divide;
            break;
        default:
            strategy->execute = NULL;
            break;
    }
}

int main() {
    srand(time(NULL));
    int num1 = rand() % 100;
    int num2 = rand() % 100;
    int operation = rand() % 4 + 1; // Random operation from 1 to 4

    Strategy strategy;
    set_strategy(&strategy, operation);

    if (strategy.execute != NULL) {
        int result = strategy.execute(num1, num2);
        printf("Result of operation %d on %d and %d is %d\n", operation, num1, num2, result);
    } else {
        printf("Invalid operation\n");
    }

    return 0;
}