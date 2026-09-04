#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Strategy Interface
typedef struct Strategy {
    void (*execute)(int*);
} Strategy;

// Concrete Strategy A
void strategyA(int* data) {
    for (int i = 0; i < SIZE; i++) {
        data[i] = data[i] * 2;
    }
}

// Concrete Strategy B
void strategyB(int* data) {
    for (int i = 0; i < SIZE; i++) {
        data[i] = data[i] + 5;
    }
}

// Context
void context(Strategy* strategy, int* data) {
    strategy->execute(data);
}

int main() {
    srand(time(0));
    int data[SIZE];

    // Initialize data
    for (int i = 0; i < SIZE; i++) {
        data[i] = rand() % 100;
    }

    // Randomly choose a strategy
    Strategy* strategy;
    if (rand() % 2 == 0) {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
    } else {
        strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
    }

    // Execute the strategy
    context(strategy, data);

    // Print the modified data
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    free(strategy);

    return 0;
}