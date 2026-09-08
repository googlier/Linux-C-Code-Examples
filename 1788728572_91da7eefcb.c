#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

void performOperation(Strategy *strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));

    int numbers[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        numbers[i] = rand() % 100;
    }

    Singleton *singleton = getInstance();
    singleton->value = numbers[0];

    Strategy *strategy = (rand() % 2 == 0) ? (Strategy *)&strategyA : (Strategy *)&strategyB;

    printf("Random numbers:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    printf("Singleton Value: %d\n", singleton->value);

    printf("Performing operation with strategy:\n");
    performOperation(strategy, numbers[0]);

    return 0;
}