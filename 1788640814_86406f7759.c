#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
    }
    return instance;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

void notifyObservers(Observer *observers, int data) {
    while (observers != NULL) {
        observers->update(data);
        observers = observers->next;
    }
}

// Subject Pattern
typedef struct Subject {
    Observer *observers;
} Subject;

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject *subject, Observer *observer) {
    Observer *current = subject->observers;
    Observer *previous = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject->observers = current->next;
            } else {
                previous->next = current->next;
            }
            free(observer);
            return;
        }
        previous = current;
        current = current->next;
    }
}

void setSubjectData(Subject *subject, int data) {
    Singleton *singleton = getInstance(data);
    notifyObservers(subject->observers, singleton->data);
}

// Main function
int main() {
    srand(time(NULL));

    Subject *subject = (Subject*)malloc(sizeof(Subject));
    subject->observers = NULL;

    Observer *observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = (void (*)(int))printf;
    observer1->next = NULL;
    attach(subject, observer1);

    Observer *observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = (void (*)(int))printf;
    observer2->next = NULL;
    attach(subject, observer2);

    for (int i = 0; i < 5; i++) {
        setSubjectData(subject, rand() % 100);
    }

    detach(subject, observer1);
    detach(subject, observer2);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}