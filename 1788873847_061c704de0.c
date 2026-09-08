#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int, int);
} Strategy;

void add(int a, int b) {
    printf("Add: %d + %d = %d\n", a, b, a + b);
}

void subtract(int a, int b) {
    printf("Subtract: %d - %d = %d\n", a, b, a - b);
}

Strategy strategies[] = { {add}, {subtract} };

// Factory Design Pattern
typedef struct {
    Strategy* (*createStrategy)(int);
} StrategyFactory;

Strategy* createAddStrategy(int data) {
    (void)data;
    return &strategies[0];
}

Strategy* createSubtractStrategy(int data) {
    (void)data;
    return &strategies[1];
}

StrategyFactory factory = { .createStrategy = createAddStrategy };

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void addObserver(Observer* head, Observer* newObserver) {
    if (head == NULL) {
        head = newObserver;
    } else {
        Observer* current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newObserver;
    }
}

void notifyObservers(Observer* head, int data) {
    Observer* current = head;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

void observerUpdate(int data) {
    printf("Observer Update: %d\n", data);
}

int main() {
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy* strategy = factory.createStrategy(singleton->data);
    strategy->execute(singleton->data, 5);

    Observer observer = { .update = observerUpdate };
    addObserver(NULL, &observer);
    notifyObservers(&observer, singleton->data);

    return 0;
}