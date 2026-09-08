#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int initialValue) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->value = initialValue;
        instance->instance = instance;
    }
    return instance;
}

// Observer Pattern Implementation
typedef struct Observer {
    int (*update)(struct Observer *, int);
    struct Observer *next;
} Observer;

void addObserver(Observer **head, int (*update)(Observer *, int)) {
    Observer *newObserver = (Observer *)malloc(sizeof(Observer));
    newObserver->update = update;
    newObserver->next = *head;
    *head = newObserver;
}

void notifyObservers(Observer *head, int newValue) {
    while (head != NULL) {
        head->update(head, newValue);
        head = head->next;
    }
}

// State Pattern Implementation
typedef struct State {
    void (*handle)(int);
} State;

void ConcreteStateA(int newValue) {
    printf("State A handling value: %d\n", newValue);
}

void ConcreteStateB(int newValue) {
    printf("State B handling value: %d\n", newValue);
}

State stateA = {ConcreteStateA};
State stateB = {ConcreteStateB};

// Strategy Pattern Implementation
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void StrategyA(int newValue) {
    printf("Executing Strategy A with value: %d\n", newValue);
}

void StrategyB(int newValue) {
    printf("Executing Strategy B with value: %d\n", newValue);
}

Strategy strategyA = {StrategyA};
Strategy strategyB = {StrategyB};

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance(0);
    Observer *observers = NULL;
    State *current_state = &stateA;
    Strategy *current_strategy = &strategyA;

    addObserver(&observers, [](Observer *observer, int newValue) {
        printf("Observer received value: %d\n", newValue);
    });

    for (int i = 0; i < 10; i++) {
        int newValue = rand() % 100;
        singleton->value = newValue;
        current_state->handle(newValue);
        current_strategy->execute(newValue);
        notifyObservers(observers, newValue);
        if (i % 2 == 0) {
            current_state = i % 2 == 0 ? &stateA : &stateB;
            current_strategy = i % 2 == 0 ? &strategyA : &strategyB;
        }
    }

    return 0;
}