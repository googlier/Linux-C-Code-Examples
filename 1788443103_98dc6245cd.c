#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES] = {0};
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instances[count].value = rand() % 100;
        count++;
    }

    return &instances[0];
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void executeAdd(int a) {
    printf("Result: %d + 5 = %d\n", a, a + 5);
}

void executeSubtract(int a) {
    printf("Result: %d - 3 = %d\n", a, a - 3);
}

Strategy strategies[] = {executeAdd, executeSubtract};
int strategyIndex = 0;

void setStrategy(int index) {
    strategyIndex = index % 2;
}

void runStrategy(int a) {
    strategies[strategyIndex](a);
}

int main() {
    srand(time(NULL));

    int randomValue = getInstance()->value;
    runStrategy(randomValue);

    return 0;
}