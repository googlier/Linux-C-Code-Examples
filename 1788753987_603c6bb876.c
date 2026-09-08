#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Pattern
static int instance = 0;

int getInstance() {
    if(instance == 0) {
        instance = 1;
        return 1;
    }
    return 0;
}

// Strategy Pattern
typedef struct {
    void (*execute)(int, int);
} Strategy;

void add(int a, int b) {
    printf("Result: %d + %d = %d\n", a, b, a + b);
}

void subtract(int a, int b) {
    printf("Result: %d - %d = %d\n", a, b, a - b);
}

void multiply(int a, int b) {
    printf("Result: %d * %d = %d\n", a, b, a * b);
}

void divide(int a, int b) {
    if(b != 0) {
        printf("Result: %d / %d = %.2f\n", a, b, (float)a / b);
    } else {
        printf("Error: Division by zero\n");
    }
}

Strategy strategies[4] = {
    {add},
    {subtract},
    {multiply},
    {divide}
};

void executeStrategy(int choice, int a, int b) {
    if(choice >= 0 && choice < 4) {
        strategies[choice].execute(a, b);
    } else {
        printf("Invalid choice\n");
    }
}

int main() {
    srand(time(NULL));
    int a = rand() % MAX_SIZE;
    int b = rand() % MAX_SIZE;
    int choice = rand() % 4;

    printf("Number 1: %d\n", a);
    printf("Number 2: %d\n", b);
    printf("Choice: %d\n", choice);

    if(getInstance()) {
        executeStrategy(choice, a, b);
    } else {
        printf("Instance already created\n");
    }

    return 0;
}