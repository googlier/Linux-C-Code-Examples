#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int num) {
    printf("Strategy A: %d * 2 = %d\n", num, num * 2);
}

void strategyB(int num) {
    printf("Strategy B: %d + 10 = %d\n", num, num + 10);
}

void executeStrategy(Strategy strategy, int num) {
    strategy(num);
}

int main() {
    srand(time(NULL));
    int num = rand() % 100;

    // Singleton Pattern Usage
    Singleton* instance = getInstance();
    instance->data = num;

    printf("Singleton Data: %d\n", instance->data);

    // Strategy Pattern Usage
    Strategy strategy = (rand() % 2 == 0) ? strategyA : strategyB;
    executeStrategy(strategy, num);

    return 0;
}