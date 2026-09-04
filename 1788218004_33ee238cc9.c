#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

void addObserver(Observer** head, void (*update)(int)) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->next = *head;
    newObserver->update = update;
    *head = newObserver;
}

void notifyObservers(Observer* head, int value) {
    Observer* current = head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

// Problem: Generate a random number and notify observers when the number is even or odd
int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    Observer* observers = NULL;

    addObserver(&observers, [](int value) {
        if (value % 2 == 0) {
            printf("Even number generated: %d\n", value);
        }
    });

    addObserver(&observers, [](int value) {
        if (value % 2 != 0) {
            printf("Odd number generated: %d\n", value);
        }
    });

    int randomNumber = singleton->value;
    printf("Generated number: %d\n", randomNumber);
    notifyObservers(observers, randomNumber);

    return 0;
}