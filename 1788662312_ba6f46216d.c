#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Strategy pattern
typedef struct strategy_t {
    int (*execute)(int, int);
} strategy_t;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

strategy_t strategies[] = {
    {add},
    {subtract}
};

int main() {
    srand(time(NULL));
    int a = rand() % 100;
    int b = rand() % 100;
    int choice = rand() % 2;
    int result = strategies[choice].execute(a, b);
    printf("Result: %d\n", result);
    return 0;
}