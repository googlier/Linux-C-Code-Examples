#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (Singleton::instance == NULL) {
        Singleton::instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        Singleton::instance->value = rand() % 100;
    }
    return Singleton::instance;
}

// Strategy Pattern
typedef void (*Strategy)(int);

void strategy1(int value) {
    printf("Strategy 1: %d * 2 = %d\n", value, value * 2);
}

void strategy2(int value) {
    printf("Strategy 2: %d + 10 = %d\n", value, value + 10);
}

// Context
void executeStrategy(Strategy strategy, int value) {
    strategy(value);
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy strategies[] = {strategy1, strategy2};
    int numStrategies = sizeof(strategies) / sizeof(strategies[0]);

    int randomStrategy = rand() % numStrategies;
    executeStrategy(strategies[randomStrategy], singleton->value);

    return 0;
}