#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value + 10);
}

Strategy* getStrategy(char type) {
    if (type == 'A') {
        return (Strategy*)strategyA;
    } else {
        return (Strategy*)strategyB;
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy* strategy = getStrategy('A');
    strategy(singleton->value);

    strategy = getStrategy('B');
    strategy(singleton->value);

    return 0;
}