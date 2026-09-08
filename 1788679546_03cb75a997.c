#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int*);
} Strategy;

void strategyA(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = i * 2;
    }
}

void strategyB(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = i * 3;
    }
}

void executeStrategy(Strategy* strategy, int* array) {
    strategy->execute(array);
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int array[ARRAY_SIZE];
    Strategy strategies[2] = {{strategyA}, {strategyB}};
    int strategyIndex = rand() % 2;

    executeStrategy(&strategies[strategyIndex], array);

    printf("Array with Strategy %d:\n", strategyIndex + 1);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}