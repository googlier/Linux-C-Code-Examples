#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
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

// Strategy design pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void setStrategy(Strategy* strategy, int operation) {
    if (operation == 1) {
        strategy->execute = add;
    } else {
        strategy->execute = subtract;
    }
}

int executeStrategy(Strategy* strategy, int a, int b) {
    return strategy->execute(a, b);
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategy;
    setStrategy(&strategy, rand() % 2 + 1);
    int a = rand() % 100;
    int b = rand() % 100;
    printf("Result: %d\n", executeStrategy(&strategy, a, b));

    return 0;
}