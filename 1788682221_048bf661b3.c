#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % MAX_NUM;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d + 5 = %d\n", num, num + 5);
}

void executeStrategy(Strategy* strategy, int num) {
    strategy->execute(num);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    int choice = rand() % 2;

    if (choice == 0) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }

    executeStrategy(strategy, singleton->value);

    free(strategy);
    return 0;
}