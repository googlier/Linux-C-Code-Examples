#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Observer pattern
typedef struct Observer {
    int value;
    struct Observer *next;
} Observer;

typedef struct Subject {
    Observer *observers;
} Subject;

void addObserver(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject *subject, int newValue) {
    Observer *observer = subject->observers;
    while (observer) {
        observer->value = newValue;
        observer = observer->next;
    }
}

// Strategy pattern
typedef void (*Strategy)(int);

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

void executeStrategy(Strategy strategy, int value) {
    strategy(value);
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.observers = NULL;

    Observer observers[SIZE];
    for (int i = 0; i < SIZE; i++) {
        observers[i].value = 0;
    }

    for (int i = 0; i < SIZE; i++) {
        addObserver(&subject, &observers[i]);
    }

    int randomValue = rand() % 100;
    notifyObservers(&subject, randomValue);

    Strategy strategies[2] = {strategyA, strategyB};
    int randomStrategyIndex = rand() % 2;
    executeStrategy(strategies[randomStrategyIndex], randomValue);

    return 0;
}