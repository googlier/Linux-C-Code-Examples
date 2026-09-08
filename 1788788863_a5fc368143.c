#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

void deleteInstance() {
    Singleton* instance = getInstance(0);
    free(instance);
}

// Strategy Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int add(int a) {
    return a + 1;
}

int subtract(int a) {
    return a - 1;
}

void setStrategy(Strategy* strategy, int (*func)(int)) {
    strategy->execute = func;
}

// State Pattern
typedef struct State {
    void (*handle)(int);
} State;

void state1(int data) {
    printf("State 1: %d\n", data);
}

void state2(int data) {
    printf("State 2: %d\n", data);
}

void setState(State* state, void (*func)(int)) {
    state->handle = func;
}

int main() {
    srand(time(NULL));
    int random_data = rand() % 100;
    Singleton* singleton = getInstance(random_data);
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategy;
    int random_operation = rand() % 2;
    if (random_operation == 0) {
        setStrategy(&strategy, add);
    } else {
        setStrategy(&strategy, subtract);
    }
    printf("Result after operation: %d\n", strategy.execute(random_data));

    State state;
    int random_state = rand() % 2;
    if (random_state == 0) {
        setState(&state, state1);
    } else {
        setState(&state, state2);
    }
    state.handle(random_data);

    deleteInstance();
    return 0;
}