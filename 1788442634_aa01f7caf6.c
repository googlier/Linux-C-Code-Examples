#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Strategy Pattern
typedef struct {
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
        printf("Error: Division by zero\n");
        return 0;
    }
}

void setStrategy(Strategy *strategy, int operation) {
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
            printf("Invalid operation\n");
            strategy->execute = NULL;
    }
}

int main() {
    srand(time(NULL));
    int num1 = rand() % MAX_NUM + 1;
    int num2 = rand() % MAX_NUM + 1;
    int operation = rand() % 4 + 1;

    Strategy strategy;
    setStrategy(&strategy, operation);

    if (strategy.execute != NULL) {
        printf("Result: %d\n", strategy.execute(num1, num2));
    }

    return 0;
}