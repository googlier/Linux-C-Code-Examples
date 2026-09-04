#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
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

int main() {
    srand(time(0));
    int a = rand() % 100, b = rand() % 100;

    Singleton* singleton = getInstance();
    singleton->value = a;

    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    int choice = rand() % 4;

    switch (choice) {
        case 0:
            strategy->execute = add;
            break;
        case 1:
            strategy->execute = subtract;
            break;
        case 2:
            strategy->execute = multiply;
            break;
        case 3:
            strategy->execute = divide;
            break;
    }

    strategy->execute(a, b);

    free(strategy);

    return 0;
}