#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getSingletonInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy design pattern
typedef void (*Strategy)(int);

void strategyA(int value) {
    printf("Strategy A: Value is %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: Value is %d\n", value * 2);
}

void executeStrategy(Strategy s, int value) {
    s(value);
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getSingletonInstance();
    int value = singleton->value;

    Strategy strategy = (rand() % 2 == 0) ? strategyA : strategyB;
    executeStrategy(strategy, value);

    return 0;
}