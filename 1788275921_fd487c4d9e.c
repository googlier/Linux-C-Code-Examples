#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer *observers[10];
    int count;
    void (*notify)(struct Subject*);
} Subject;

void Subject_notify(Subject *subject) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(subject->count);
    }
}

void Subject_attach(Subject *subject, Observer *observer) {
    if (subject->count < 10) {
        subject->observers[subject->count++] = observer;
    }
}

// Problem: Generate a random number between 1 and 100 and notify observers when the number changes

int main() {
    srand(time(0));
    Singleton *singleton = getInstance();
    singleton->value = rand() % 100 + 1;

    Subject subject;
    subject.count = 0;
    subject.notify = Subject_notify;

    Observer observer1 = { .update = (void (*)(int))printf };
    Observer observer2 = { .update = (void (*)(int))printf };

    Subject_attach(&subject, &observer1);
    Subject_attach(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        singleton->value = rand() % 100 + 1;
        subject.notify(&subject);
    }

    return 0;
}