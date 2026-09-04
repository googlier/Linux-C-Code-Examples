#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* observers;
    int value;
} Subject;

void notifyObservers(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(subject->value);
        current = current->next;
    }
}

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void updateValue(Subject* subject, int newValue) {
    subject->value = newValue;
    notifyObservers(subject);
}

// Visitor Design Pattern
typedef struct Visitor {
    void (*visit)(int);
    struct Visitor* next;
} Visitor;

void visitNumber(Visitor* visitor, int number) {
    visitor->visit(number);
}

void acceptNumber(Visitor* visitor, int number) {
    visitor->visit(number);
}

int main() {
    srand(time(0));

    Subject subject = {NULL, 0};
    Observer observer1 = {NULL, NULL};
    Observer observer2 = {NULL, NULL};
    Visitor visitor = {NULL, NULL};

    observer1.update = printf;
    observer2.update = printf;
    visitor.visit = visitNumber;

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    int randomValue = rand() % 100;
    updateValue(&subject, randomValue);

    acceptNumber(&visitor, randomValue);

    return 0;
}