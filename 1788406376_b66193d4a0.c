#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)();
} Strategy;

void operationA() {
    printf("Operation A\n");
}

void operationB() {
    printf("Operation B\n");
}

Strategy* getStrategy(char* type) {
    if (strcmp(type, "A") == 0) {
        static Strategy strategyA;
        strategyA.operation = operationA;
        return &strategyA;
    } else if (strcmp(type, "B") == 0) {
        static Strategy strategyB;
        strategyB.operation = operationB;
        return &strategyB;
    }
    return NULL;
}

// State Design Pattern
typedef struct {
    void (*state)();
} State;

void stateA() {
    printf("State A\n");
}

void stateB() {
    printf("State B\n");
}

State* getState(char* type) {
    if (strcmp(type, "A") == 0) {
        static State stateA;
        stateA.state = stateA;
        return &stateA;
    } else if (strcmp(type, "B") == 0) {
        static State stateB;
        stateB.state = stateB;
        return &stateB;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    // Strategy
    Strategy* strategy = getStrategy("A");
    strategy->operation();

    // State
    State* state = getState("B");
    state->state();

    return 0;
}