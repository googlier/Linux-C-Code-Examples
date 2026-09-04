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
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    int value;
    struct Observer *next;
} Observer;

typedef struct Subject {
    Observer *observers;
    int state;
} Subject;

void attach(Subject *subject, Observer *observer) {
    if (subject->observers == NULL) {
        subject->observers = observer;
    } else {
        Observer *temp = subject->observers;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = observer;
    }
}

void notify(Subject *subject) {
    Observer *temp = subject->observers;
    while (temp != NULL) {
        temp->value = subject->state;
        temp = temp->next;
    }
}

void setState(Subject *subject, int state) {
    subject->state = state;
    notify(subject);
}

int main() {
    srand(time(NULL));
    Subject subject = {NULL, 0};
    Observer observer1 = {0, NULL};
    Observer observer2 = {0, NULL};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    setState(&subject, 42);

    printf("Observer 1 Value: %d\n", observer1.value);
    printf("Observer 2 Value: %d\n", observer2.value);

    return 0;
}