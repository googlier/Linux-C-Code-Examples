#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
typedef struct {
    void (*execute)(int, int);
} Strategy;

void add(int a, int b) {
    printf("Result: %d\n", a + b);
}

void subtract(int a, int b) {
    printf("Result: %d\n", a - b);
}

void multiply(int a, int b) {
    printf("Result: %d\n", a * b);
}

void divide(int a, int b) {
    if (b != 0) {
        printf("Result: %f\n", (float)a / b);
    } else {
        printf("Error: Division by zero\n");
    }
}

Strategy* choose_strategy(int operation) {
    static Strategy strategies[] = {
        {add},
        {subtract},
        {multiply},
        {divide}
    };
    return &strategies[operation];
}

int main() {
    srand(time(NULL));
    int operation = rand() % 4;
    int num1 = rand() % 100;
    int num2 = rand() % 100;

    Strategy* strategy = choose_strategy(operation);

    printf("Operation: %d\n", operation);
    printf("Numbers: %d, %d\n", num1, num2);

    strategy->execute(num1, num2);

    return 0;
}