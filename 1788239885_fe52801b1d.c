#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Pattern Implementation
typedef struct {
    void (*createInstance)();
} Factory;

void createInstance() {
    Singleton* instance = getInstance();
    instance->value = rand() % 100;
}

Factory factory = {createInstance};

// Observer Pattern Implementation
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

Observer* head = NULL;

void addObserver(Observer* obs) {
    obs->next = head;
    head = obs;
}

void notifyObservers(int value) {
    Observer* current = head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

// Strategy Pattern Implementation
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: Value is %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: Value is %d\n", value);
}

Strategy strategies[2] = {strategyA, strategyB};

// Main Function
int main() {
    srand(time(NULL));
    factory.createInstance();
    Singleton* instance = getInstance();
    printf("Initial Value: %d\n", instance->value);
    Observer observer = {notifyObservers};
    addObserver(&observer);
    strategies[rand() % 2](instance->value);
    return 0;
}