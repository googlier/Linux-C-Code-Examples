#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    int (*calculate)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

void setStrategy(Strategy* strategy, int (*func)(int, int)) {
    strategy->calculate = func;
}

// State Design Pattern
typedef struct {
    void (*action)(void);
} State;

void actionA(void) {
    printf("State A\n");
}

void actionB(void) {
    printf("State B\n");
}

void setState(State* state, void (*func)(void)) {
    state->action = func;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Strategy Pattern Usage
    Strategy strategy;
    setStrategy(&strategy, add);
    printf("Addition: %d\n", strategy.calculate(5, 3));

    setStrategy(&strategy, subtract);
    printf("Subtraction: %d\n", strategy.calculate(5, 3));

    // State Pattern Usage
    State state;
    setState(&state, actionA);
    state.action();

    setState(&state, actionB);
    state.action();

    return 0;
}