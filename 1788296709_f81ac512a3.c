#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing Strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing Strategy B with data: %d\n", data);
}

int main() {
    srand(time(NULL));

    int randomData = rand() % 100;

    Strategy* strategies[] = {strategyA, strategyB};
    int strategyIndex = rand() % 2;

    Singleton* singleton = getInstance();
    singleton->data = randomData;

    strategies[strategyIndex](singleton->data);

    return 0;
}