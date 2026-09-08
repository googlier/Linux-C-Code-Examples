#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void notifyObservers(int value) {
    Observer* current = head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

void addObserver(Observer* observer) {
    observer->next = head;
    head = observer;
}

void removeObserver(Observer* observer) {
    if (head == observer) {
        head = observer->next;
        return;
    }
    Observer* current = head;
    while (current->next != observer) {
        current = current->next;
    }
    current->next = observer->next;
}

// Subject Interface
typedef struct {
    void (*attach)(Observer*);
    void (*detach)(Observer*);
    void (*notify)();
} Subject;

Subject* createSubject() {
    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->attach = addObserver;
    subject->detach = removeObserver;
    subject->notify = notifyObservers;
    return subject;
}

// Concrete Subject
typedef struct {
    Subject base;
    int state;
} ConcreteSubject;

void concreteSubjectSetState(ConcreteSubject* subject, int state) {
    subject->state = state;
    subject->base.notify();
}

// Observer Implementation
void observerUpdate(int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Observer observer1 = {observerUpdate, NULL};
    Observer observer2 = {observerUpdate, NULL};

    ConcreteSubject* subject = (ConcreteSubject*)createSubject();

    subject->base.attach(&observer1);
    subject->base.attach(&observer2);

    concreteSubjectSetState(subject, getInstance()->value);

    subject->base.detach(&observer1);

    concreteSubjectSetState(subject, getInstance()->value);

    free(subject);

    return 0;
}