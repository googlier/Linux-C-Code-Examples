#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(struct Observer*);
} Observer;

typedef struct Subject {
    int data;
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

void notify(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer);
        observer = observer->next;
    }
}

void update(Observer *observer) {
    printf("Observer updated with value: %d\n", getInstance()->value);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};
    Observer observer1 = {NULL, update};
    Observer observer2 = {NULL, update};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    printf("Initial value: %d\n", getInstance()->value);
    subject.data = 1;
    notify(&subject);

    detach(&subject, &observer1);

    subject.data = 2;
    notify(&subject);

    return 0;
}