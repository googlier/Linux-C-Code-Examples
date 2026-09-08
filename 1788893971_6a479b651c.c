#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Design Pattern: Strategy
typedef struct {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy strategy = {add};

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    int result = strategy.execute(a, b);
    printf("Random numbers: %d, %d\n", a, b);
    printf("Result: %d\n", result);
    return 0;
}