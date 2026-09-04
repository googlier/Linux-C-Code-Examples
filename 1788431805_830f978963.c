#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B: %d\n", value);
}

// Factory Design Pattern
typedef struct Factory {
    Strategy* (*createStrategy)(void);
} Factory;

Factory factoryA = {
    .createStrategy = strategyA
};

Factory factoryB = {
    .createStrategy = strategyB
};

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

void addObserver(Observer **head, Observer *observer) {
    observer->next = *head;
    *head = observer;
}

void notifyObservers(Observer *head, int value) {
    while (head != NULL) {
        head->update(value);
        head = head->next;
    }
}

// Main Program
int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance(rand() % 100);
    printf("Singleton Data: %d\n", singleton->data);

    Factory* factory = rand() % 2 == 0 ? &factoryA : &factoryB;
    Strategy* strategy = factory->createStrategy;

    Observer observer1 = {.update = strategyA};
    Observer observer2 = {.update = strategyB};
    Observer *head = NULL;
    addObserver(&head, &observer1);
    addObserver(&head, &observer2);

    notifyObservers(head, singleton->data);

    return 0;
}