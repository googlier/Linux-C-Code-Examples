#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
    int instanceCount;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if(instance.instanceCount < MAX_INSTANCE) {
        instance.value = rand() % 100;
        instance.instanceCount++;
        return &instance;
    }
    return NULL;
}

// Observer Pattern
typedef struct {
    int state;
    void (*update)(void*);
} Observer;

Observer observers[10];
int observerCount = 0;

void addObserver(Observer* observer) {
    observers[observerCount++] = *observer;
}

void notifyObservers() {
    for(int i = 0; i < observerCount; i++) {
        observers[i].update(&observers[i]);
    }
}

// Strategy Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing Strategy A with value: %d\n", value);
}

void strategyB(int value) {
    printf("Executing Strategy B with value: %d\n", value);
}

Strategy strategies[2] = {strategyA, strategyB};

void runStrategy(int value) {
    strategies[rand() % 2](value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    if(singleton != NULL) {
        printf("Singleton Value: %d\n", singleton->value);
    }

    Observer observer1 = {0, notifyObservers};
    addObserver(&observer1);

    runStrategy(singleton->value);

    return 0;
}