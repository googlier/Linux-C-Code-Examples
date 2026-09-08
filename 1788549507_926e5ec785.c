#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

void notifyObservers(Observer *observers, int value) {
    Observer *current = observers;
    while (current) {
        current->update(value);
        current = current->next;
    }
}

void addObservers(Observer **observers, Observer *newObserver) {
    newObserver->next = *observers;
    *observers = newObserver;
}

void removeObservers(Observer **observers, Observer *observer) {
    Observer *current = *observers;
    Observer *prev = NULL;

    if (current == observer) {
        *observers = current->next;
        free(current);
        return;
    }

    while (current && current != observer) {
        prev = current;
        current = current->next;
    }

    if (current) {
        prev->next = current->next;
        free(current);
    }
}

// Subject pattern
typedef struct Subject {
    Observer *observers;
} Subject;

void attach(Subject *subject, Observer *observer) {
    addObservers(&subject->observers, observer);
}

void detach(Subject *subject, Observer *observer) {
    removeObservers(&subject->observers, observer);
}

void setNumber(Subject *subject, int value) {
    notifyObservers(subject->observers, value);
}

// Problem: Implement a program that generates a random number and notifies observers when the number changes

int main() {
    Subject subject;
    subject.observers = NULL;

    Observer observer1 = { .update = printf };
    Observer observer2 = { .update = printf };

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    srand(time(NULL));
    int currentNumber = rand() % 100;

    for (int i = 0; i < 10; i++) {
        int newNumber = rand() % 100;
        if (newNumber != currentNumber) {
            currentNumber = newNumber;
            setNumber(&subject, currentNumber);
        }
        sleep(1);
    }

    detach(&subject, &observer1);
    detach(&subject, &observer2);

    return 0;
}