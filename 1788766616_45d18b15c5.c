#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setData(Singleton* instance, int data) {
    instance->data = data;
}

int getData(Singleton* instance) {
    return instance->data;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(void*);
    struct Observer* next;
} Observer;

typedef struct {
    Observer* head;
    void (*notify)(void);
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    if (subject->head == NULL) {
        subject->head = observer;
    } else {
        Observer* current = subject->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
}

void removeObserver(Subject* subject, Observer* observer) {
    if (subject->head == observer) {
        subject->head = observer->next;
    } else {
        Observer* current = subject->head;
        while (current->next != observer) {
            current = current->next;
        }
        current->next = observer->next;
    }
}

void notifyObservers(Subject* subject) {
    Observer* current = subject->head;
    while (current != NULL) {
        current->update(subject);
        current = current->next;
    }
}

void update(Subject* subject) {
    printf("Data updated to %d\n", getData(getInstance()));
}

// Problem: Implement a system where a single data value is updated and all observers are notified

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    Subject subject;
    subject.head = NULL;

    Observer observer1;
    observer1.update = update;
    observer1.next = NULL;

    Observer observer2;
    observer2.update = update;
    observer2.next = NULL;

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    setData(singleton, 10);
    notifyObservers(&subject);

    setData(singleton, 20);
    notifyObservers(&subject);

    return 0;
}