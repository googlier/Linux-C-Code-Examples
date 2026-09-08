#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    int data;
    struct Observer *next;
} Observer;

typedef struct Subject {
    Observer *head;
} Subject;

void addObserver(Subject *subject, Observer *observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void notifyObservers(Subject *subject, int newData) {
    Observer *observer = subject->head;
    while (observer != NULL) {
        observer->data = newData;
        observer = observer->next;
    }
}

// Problem: Implement a simple publisher-subscriber pattern using the Observer design pattern and ensure that data is only updated once per second.

int main() {
    srand(time(NULL));
    Subject *subject = (Subject*)malloc(sizeof(Subject));
    subject->head = NULL;

    Observer *observer1 = (Observer*)malloc(sizeof(Observer));
    Observer *observer2 = (Observer*)malloc(sizeof(Observer));

    addObserver(subject, observer1);
    addObserver(subject, observer2);

    while (1) {
        int newData = rand() % 100;
        notifyObservers(subject, newData);
        printf("Observer 1: %d, Observer 2: %d\n", observer1->data, observer2->data);
        sleep(1);
    }

    return 0;
}