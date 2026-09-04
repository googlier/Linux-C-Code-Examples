#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Observer pattern
typedef struct Observer {
    int value;
    struct Observer* next;
} Observer;

void addObserver(Observer** head, int value) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->value = value;
    newObserver->next = *head;
    *head = newObserver;
}

void notifyObservers(Observer* head, int newValue) {
    Observer* current = head;
    while (current != NULL) {
        current->value = newValue;
        current = current->next;
    }
}

// Strategy pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int value) {
    printf("Executing strategy A: %d\n", value);
}

void strategyB(int value) {
    printf("Executing strategy B: %d\n", value);
}

void executeStrategy(Strategy* strategy, int value) {
    strategy->execute(value);
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;

    Singleton* singletonInstance = getInstance(value);
    printf("Singleton value: %d\n", singletonInstance->value);

    Observer* observers = NULL;
    addObserver(&observers, value);
    addObserver(&observers, value);

    notifyObservers(observers, value + 10);
    printf("Observer value: %d\n", observers->value);
    printf("Observer next value: %d\n", observers->next->value);

    Strategy* strategies[2] = { (Strategy*)strategyA, (Strategy*)strategyB };
    int randomStrategy = rand() % 2;
    executeStrategy(&strategies[randomStrategy], value);

    return 0;
}