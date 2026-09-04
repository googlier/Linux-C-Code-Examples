#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

static Singleton* instances[MAX_INSTANCES] = {NULL};

Singleton* getSingleton(int val) {
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instances[count] = (Singleton*)malloc(sizeof(Singleton));
        instances[count]->value = val;
        count++;
    }
    return instances[0];
}

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*);
    struct Observer* next;
} Observer;

void updateObserver(Observer* observer) {
    if (observer->next != NULL) {
        observer->next->update(observer->next);
    }
}

// Subject Class
typedef struct Subject {
    Observer* observers;
    int data;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notify(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        updateObserver(observer);
        observer = observer->next;
    }
}

// Problem: Implement a program that updates the data of a subject and notifies all observers.
int main() {
    srand(time(NULL));

    Subject subject;
    subject.observers = NULL;
    subject.data = rand() % 100;

    Observer observer1;
    observer1.update = (void (*)(struct Observer*))printf("Observer 1: Data is %d\n", subject.data);
    observer1.next = NULL;

    Observer observer2;
    observer2.update = (void (*)(struct Observer*))printf("Observer 2: Data is %d\n", subject.data);
    observer2.next = NULL;

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    subject.data = rand() % 100;
    notify(&subject);

    return 0;
}