#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategyA(int x) {
    return x * 2;
}

int strategyB(int x) {
    return x + 5;
}

int executeStrategy(Strategy *strategy, int x) {
    return strategy->execute(x);
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Strategy strategies[2] = {
        { strategyA },
        { strategyB }
    };

    int x = rand() % 10;
    printf("Original value: %d\n", x);
    printf("Strategy A result: %d\n", executeStrategy(&strategies[0], x));
    printf("Strategy B result: %d\n", executeStrategy(&strategies[1], x));

    return 0;
}