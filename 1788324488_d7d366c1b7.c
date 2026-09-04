#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

Observer observers[SIZE];
int observerCount = 0;

void addObserver(Observer observer) {
    observers[observerCount++] = observer;
}

void notifyObservers(int value) {
    for (int i = 0; i < observerCount; i++) {
        observers[i].update(value);
    }
}

// Subject Pattern
void setValue(int value) {
    getInstance()->value = value;
    notifyObservers(value);
}

// Strategy Pattern
typedef struct {
    void (*algorithm)(int);
} Strategy;

void algorithmA(int value) {
    printf("Strategy A: %d\n", value);
}

void algorithmB(int value) {
    printf("Strategy B: %d\n", value);
}

Strategy strategies[2] = {algorithmA, algorithmB};

void executeStrategy(int strategyIndex, int value) {
    strategies[strategyIndex](value);
}

int main() {
    srand(time(NULL));

    Observer observer = {.update = printf};
    addObserver(observer);

    setValue(42);
    executeStrategy(rand() % 2, getInstance()->value);

    return 0;
}