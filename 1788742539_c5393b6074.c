#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int);
} Observer;

void addObserver(Observer **head, Observer *newObserver) {
    newObserver->next = *head;
    *head = newObserver;
}

void notifyObservers(Observer *head, int data) {
    while (head != NULL) {
        head->update(data);
        head = head->next;
    }
}

// Subject Interface
typedef struct Subject {
    Observer *observers;
    void (*attach)(struct Subject *, Observer *);
    void (*notify)(struct Subject *, int);
} Subject;

void subjectAttach(Subject *subject, Observer *observer) {
    addObserver(&subject->observers, observer);
}

void subjectNotify(Subject *subject, int data) {
    notifyObservers(subject->observers, data);
}

// Concrete Subject
typedef struct ConcreteSubject {
    Subject subject;
    int state;
} ConcreteSubject;

void concreteSubjectSetState(ConcreteSubject *concreteSubject, int newState) {
    concreteSubject->state = newState;
    subjectNotify(&concreteSubject->subject, newState);
}

// Concrete Observer
typedef struct ConcreteObserver {
    Observer observer;
    void (*display)(int);
} ConcreteObserver;

void concreteObserverUpdate(int data) {
    ((ConcreteObserver *)concreteObserver->next)->display(data);
}

void concreteObserverDisplay(int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    srand(time(NULL));
    ConcreteSubject subject;
    ConcreteObserver observer1, observer2;

    subject.subject.attach = subjectAttach;
    subject.subject.notify = subjectNotify;
    observer1.observer.update = concreteObserverUpdate;
    observer1.display = concreteObserverDisplay;
    observer2.observer.update = concreteObserverUpdate;
    observer2.display = concreteObserverDisplay;

    subject.subject.attach(&subject.subject, &observer1.observer);
    subject.subject.attach(&subject.subject, &observer2.observer);

    for (int i = 0; i < 5; i++) {
        concreteSubjectSetState(&subject, rand() % 100);
        sleep(1);
    }

    return 0;
}