#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = instance;
        instance->data = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int);
} Observer;

void notifyObservers(int data) {
    Observer *current = observerList;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

Observer *observerList = NULL;

void addObserver(Observer *observer) {
    observer->next = observerList;
    observerList = observer;
}

void observerUpdate(int data) {
    printf("Observer received data: %d\n", data);
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing strategy B with data: %d\n", data);
}

Strategy strategyAInstance = {strategyA};
Strategy strategyBInstance = {strategyB};

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(int);
} Factory;

Factory strategyFactoryA = {strategyAInstance.execute};
Factory strategyFactoryB = {strategyBInstance.execute};

Strategy* createStrategy(int type) {
    if (type == 1) {
        return strategyFactoryA.createStrategy;
    } else {
        return strategyFactoryB.createStrategy;
    }
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Observer observer = {NULL, observerUpdate};
    addObserver(&observer);

    int data = rand() % 100;
    notifyObservers(data);

    Strategy* strategy = createStrategy(rand() % 2 + 1);
    strategy(data);

    return 0;
}