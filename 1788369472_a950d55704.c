#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int state;
    Observer *observers;
} Subject;

void addObserver(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void removeObserver(Subject *subject, Observer *observer) {
    Observer *current = subject->observers;
    Observer *previous = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject->observers = current->next;
            } else {
                previous->next = current->next;
            }
            break;
        }
        previous = current;
        current = current->next;
    }
}

void notifyObservers(Subject *subject) {
    Observer *current = subject->observers;
    while (current != NULL) {
        current->update(subject->state);
        current = current->next;
    }
}

void updateObserver(Observer *observer, int newState) {
    printf("Observer updated with new state: %d\n", newState);
}

// Subject and Observer functions for the problem
Subject* createSubject() {
    Subject *subject = (Subject*)malloc(sizeof(Subject));
    subject->state = 0;
    subject->observers = NULL;
    return subject;
}

Observer* createObserver() {
    Observer *observer = (Observer*)malloc(sizeof(Observer));
    observer->update = updateObserver;
    observer->next = NULL;
    return observer;
}

void setSubjectState(Subject *subject, int newState) {
    subject->state = newState;
    notifyObservers(subject);
}

int main() {
    srand(time(NULL));
    Subject *subject = createSubject();
    Observer *observer1 = createObserver();
    Observer *observer2 = createObserver();

    addObserver(subject, observer1);
    addObserver(subject, observer2);

    int randomState = rand() % 100;
    setSubjectState(subject, randomState);

    removeObserver(subject, observer1);

    randomState = rand() % 100;
    setSubjectState(subject, randomState);

    return 0;
}