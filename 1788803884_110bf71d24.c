#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Strategy Pattern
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
        printf("Error: Division by zero\n");
        exit(1);
    }
}

void set_strategy(Strategy *strategy, int choice) {
    switch (choice) {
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
            printf("Invalid choice\n");
            exit(1);
    }
}

int main() {
    srand(time(NULL));
    int num1 = rand() % MAX_SIZE + 1;
    int num2 = rand() % MAX_SIZE + 1;
    int choice = rand() % 4 + 1;

    Strategy strategy;
    set_strategy(&strategy, choice);

    int result = strategy.execute(num1, num2);
    printf("Result: %d\n", result);

    return 0;
}