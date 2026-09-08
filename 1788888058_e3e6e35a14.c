#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.value = value;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int value);
    struct Observer *next;
} Observer;

void notifyObservers(int value, Observer *head) {
    Observer *current = head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

void updateValue(int value) {
    printf("Value updated to: %d\n", value);
}

Observer* createObserver(void (*update)(int value)) {
    Observer *observer = (Observer*)malloc(sizeof(Observer));
    observer->update = update;
    observer->next = NULL;
    return observer;
}

// Factory Pattern
typedef void (*FactoryMethod)(int);

void createAndNotify(int value, FactoryMethod method) {
    (*method)(value);
}

// Strategy Pattern
typedef void (*Strategy)(int);

void strategyA(int value) {
    printf("Strategy A executed with value: %d\n", value);
}

void strategyB(int value) {
    printf("Strategy B executed with value: %d\n", value);
}

int main() {
    srand(time(NULL));

    // Singleton
    Singleton *singleton = getInstance(42);
    printf("Singleton value: %d\n", singleton->value);

    // Observer
    Observer *head = createObserver(updateValue);
    head->next = createObserver(updateValue);
    notifyObservers(100, head);

    // Factory
    createAndNotify(200, (FactoryMethod)getInstance);

    // Strategy
    Strategy strategy = rand() % 2 ? strategyA : strategyB;
    strategy(300);

    return 0;
}