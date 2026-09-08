#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
    int (*execute)(int);
} Strategy;

int strategyA(int num) {
    return num * num;
}

int strategyB(int num) {
    return num + 10;
}

void executeStrategy(Strategy* strategy, int num) {
    printf("Result: %d\n", strategy->execute(num));
}

int main() {
    srand(time(NULL));

    Strategy strategies[2] = { {strategyA}, {strategyB} };
    int choice = rand() % 2;

    executeStrategy(&strategies[choice], getInstance()->value);

    return 0;
}