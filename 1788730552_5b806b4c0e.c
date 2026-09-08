#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
    int (*operation)(int, int);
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
    if (b != 0) return a / b;
    else return -1;
}

Strategy strategies[] = {
    {1, add},
    {2, subtract},
    {3, multiply},
    {4, divide}
};

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    int choice = rand() % 4;
    Strategy *strategy = &strategies[choice];

    printf("Random Numbers: %d and %d\n", a, b);
    printf("Selected Operation: %d\n", strategy->value);
    printf("Result: %d\n", strategy->operation(a, b));

    return 0;
}