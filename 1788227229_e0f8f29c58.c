#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance(int value) {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->value = value;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1: %d\n", value * 2);
}

void strategy2(int value) {
    printf("Strategy 2: %d\n", value * 3);
}

int main() {
    srand(time(NULL));

    // Singleton
    struct Singleton* singleton = getInstance(rand() % 100);
    printf("Singleton Value: %d\n", singleton->value);

    // Strategy
    Strategy* strategy;
    if (rand() % 2 == 0) {
        strategy = (Strategy*) malloc(sizeof(Strategy));
        strategy->operation = strategy1;
    } else {
        strategy = (Strategy*) malloc(sizeof(Strategy));
        strategy->operation = strategy2;
    }

    strategy->operation(singleton->value);

    free(singleton);
    free(strategy);

    return 0;
}