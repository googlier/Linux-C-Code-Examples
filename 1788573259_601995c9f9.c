#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategy1() {
    printf("Executing strategy 1\n");
}

void strategy2() {
    printf("Executing strategy 2\n");
}

Strategy strategies[] = { {strategy1}, {strategy2} };

// State Design Pattern
typedef struct State {
    void (*action)(void);
} State;

void state1() {
    printf("State 1\n");
}

void state2() {
    printf("State 2\n");
}

State states[] = { {state1}, {state2} };

int main() {
    srand(time(NULL));
    
    Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);
    
    Strategy *strategy = &strategies[rand() % 2];
    strategy->execute();
    
    State *state = &states[rand() % 2];
    state->action();
    
    return 0;
}