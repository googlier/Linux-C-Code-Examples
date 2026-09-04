#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

Observer* createObserver(void (*update)(int)) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->next = NULL;
    observer->update = update;
    return observer;
}

void notifyObservers(int newData) {
    static Observer* head = NULL;
    Observer* current = head;
    while (current != NULL) {
        current->update(newData);
        current = current->next;
    }
}

// Subject Design Pattern
typedef struct Subject {
    struct Observer* observers;
    int state;
} Subject;

void attach(Subject* subject, Observer* observer) {
    if (subject->observers == NULL) {
        subject->observers = observer;
    } else {
        Observer* current = subject->observers;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    if (current == observer) {
        subject->observers = observer->next;
    } else {
        while (current->next != observer) {
            current = current->next;
        }
        current->next = observer->next;
    }
}

void setState(Subject* subject, int newState) {
    subject->state = newState;
    notifyObservers(newState);
}

// Main
int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Subject subject;
    subject.observers = NULL;
    subject.state = 0;

    Observer* observer1 = createObserver((void (*)(int))printf);
    attach(&subject, observer1);

    Observer* observer2 = createObserver((void (*)(int))printf);
    attach(&subject, observer2);

    setState(&subject, 42);
    setState(&subject, 99);

    detach(&subject, observer1);
    setState(&subject, 100);

    return 0;
}