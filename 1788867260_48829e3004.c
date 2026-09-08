#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Factory pattern
typedef struct {
    int (*create)();
} Factory;

int createInstance1() {
    return rand() % 100;
}

int createInstance2() {
    return rand() % 200;
}

Factory factories[2] = {
    {createInstance1},
    {createInstance2}
};

// Strategy pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

Strategy strategies[2] = {
    {strategyA},
    {strategyB}
};

int main() {
    srand(time(NULL));
    int factoryIndex = rand() % 2;
    int strategyIndex = rand() % 2;
    int instance = factories[factoryIndex].create();
    strategies[strategyIndex].execute(instance);
    return 0;
}