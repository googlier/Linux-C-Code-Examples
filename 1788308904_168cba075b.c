#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Pattern
typedef void (*Strategy)(int);

void strategyA(int value) {
    printf("Strategy A: Value doubled: %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: Value halved: %d\n", value / 2);
}

void context(Strategy strategy, int value) {
    strategy(value);
}

int main() {
    srand(time(NULL));

    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    struct Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    context(strategyA, singleton->value);
    context(strategyB, singleton->value);

    return 0;
}