#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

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
    }
    return -1;
}

Strategy strategies[] = { {add}, {subtract}, {multiply}, {divide} };
int strategy_count = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));
    int num1 = rand() % MAX_NUM;
    int num2 = rand() % MAX_NUM;
    int choice = rand() % strategy_count;

    int result = strategies[choice].execute(num1, num2);
    printf("Result: %d\n", result);

    return 0;
}