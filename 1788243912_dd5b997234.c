#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy Strategy;
typedef void (*Operation)(int);

struct Strategy {
    Operation operation;
};

void strategyA(int value) {
    printf("Strategy A: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value + 10);
}

void context(Strategy* strategy, int value) {
    strategy->operation(value);
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategy;
    int choice = rand() % 2;
    if (choice == 0) {
        strategy.operation = strategyA;
    } else {
        strategy.operation = strategyB;
    }

    context(&strategy, singleton->data);

    return 0;
}