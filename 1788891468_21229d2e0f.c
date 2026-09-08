#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        srand(time(NULL));
        instance.value = rand() % 100;
    }
    return instance.instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1: Value = %d\n", value);
}

void strategy2(int value) {
    printf("Strategy 2: Value = %d\n", value * 2);
}

Strategy* getStrategy(int type) {
    if (type == 1) {
        static Strategy strategy = {strategy1};
        return &strategy;
    } else {
        static Strategy strategy = {strategy2};
        return &strategy;
    }
}

int main() {
    Singleton *singleton = getInstance();
    printf("Singleton Value = %d\n", singleton->value);

    Strategy *strategy = getStrategy(rand() % 2 + 1);
    strategy->execute(singleton->value);

    return 0;
}