#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    int value;
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* observers;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject, int value) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->value = value;
        current = current->next;
    }
}

// Problem: Implement a simple random number generator and notify observers when a new number is generated

int main() {
    srand(time(NULL));
    Subject subject;
    subject.observers = NULL;

    for (int i = 0; i < SIZE; i++) {
        int randomNumber = rand() % 100;
        getInstance(randomNumber)->data = randomNumber;
        Observer* observer = (Observer*)malloc(sizeof(Observer));
        observer->value = 0;
        addObserver(&subject, observer);
        notifyObservers(&subject, randomNumber);
        printf("Random Number %d, Observer Value %d\n", randomNumber, observer->value);
    }

    return 0;
}