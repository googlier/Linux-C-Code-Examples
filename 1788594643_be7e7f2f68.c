#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*);
    struct Observer* next;
};

struct Subject {
    int state;
    Observer* firstObserver;
};

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->firstObserver;
    subject->firstObserver = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->firstObserver;
    Observer* previous = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject->firstObserver = current->next;
            } else {
                previous->next = current->next;
            }
            return;
        }
        previous = current;
        current = current->next;
    }
}

void notify(Subject* subject) {
    Observer* observer = subject->firstObserver;
    while (observer != NULL) {
        observer->update(observer);
        observer = observer->next;
    }
}

void update(Observer* observer) {
    printf("Observer updated with value: %d\n", getInstance()->value);
}

int main() {
    srand(time(NULL));
    Subject subject;
    subject.state = 0;
    subject.firstObserver = NULL;

    Observer observer1;
    observer1.update = update;
    observer1.next = NULL;

    Observer observer2;
    observer2.update = update;
    observer2.next = NULL;

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    getInstance()->value = 42;
    notify(&subject);

    detach(&subject, &observer1);
    getInstance()->value = 99;
    notify(&subject);

    return 0;
}