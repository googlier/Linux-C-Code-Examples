#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*) malloc(sizeof(int));
        *instance = 42;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategyA(int x) {
    return x * x;
}

int strategyB(int x) {
    return x + 10;
}

int strategyC(int x) {
    return x / 2;
}

int main() {
    srand(time(NULL));

    int choice = rand() % 3;
    Strategy strategies[3];
    strategies[0] = (Strategy){.execute = strategyA};
    strategies[1] = (Strategy){.execute = strategyB};
    strategies[2] = (Strategy){.execute = strategyC};

    int input = rand() % 100;
    int result = strategies[choice].execute(input);

    printf("Input: %d, Strategy: %d, Result: %d\n", input, choice + 1, result);

    // Singleton Pattern Usage
    int *singletonValue = getInstance();
    printf("Singleton Value: %d\n", *singletonValue);

    return 0;
}