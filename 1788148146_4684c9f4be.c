#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Strategy A: Value doubled = %d\n", value * 2);
}

void strategyB(int value) {
    printf("Strategy B: Value incremented = %d\n", value + 1);
}

Strategy strategies[] = {strategyA, strategyB};

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void addObserver(Observer** head, void (*update)(int)) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->update = update;
    newObserver->next = *head;
    *head = newObserver;
}

void notifyObservers(Observer* head, int value) {
    while (head != NULL) {
        head->update(value);
        head = head->next;
    }
}

// Main function
int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Strategy* strategy = strategies[rand() % 2];
    strategy(singleton->value);

    Observer* observers = NULL;
    addObserver(&observers, strategyA);
    addObserver(&observers, strategyB);

    notifyObservers(observers, singleton->value);

    Observer* current = observers;
    while (current != NULL) {
        Observer* next = current->next;
        free(current);
        current = next;
    }

    return 0;
}