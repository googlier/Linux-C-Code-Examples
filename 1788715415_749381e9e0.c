#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Strategy
typedef struct {
    void (*execute)(int, int);
} Strategy;

void add(int a, int b) {
    printf("Add: %d + %d = %d\n", a, b, a + b);
}

void subtract(int a, int b) {
    printf("Subtract: %d - %d = %d\n", a, b, a - b);
}

void multiply(int a, int b) {
    printf("Multiply: %d * %d = %d\n", a, b, a * b);
}

void divide(int a, int b) {
    if (b != 0) {
        printf("Divide: %d / %d = %f\n", a, b, (float)a / b);
    } else {
        printf("Error: Division by zero\n");
    }
}

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;

    Strategy* strategy;
    int choice = rand() % 4;

    if (choice == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = add;
    } else if (choice == 1) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = subtract;
    } else if (choice == 2) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = multiply;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = divide;
    }

    strategy->execute(a, b);

    free(strategy);

    return 0;
}