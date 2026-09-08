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

// Factory Design Pattern
typedef struct {
    void (*create)(int*);
} Factory;

Factory getFactory() {
    Factory factory = {getInstance};
    return factory;
}

// Observer Design Pattern
typedef struct {
    void (*update)(int);
} Observer;

void updateObserver(Observer* observer, int value) {
    observer->update(value);
}

// Subject Design Pattern
typedef struct {
    Observer* observers[10];
    int count;
    void (*attach)(Observer*);
    void (*detach)(Observer*);
    void (*notify)(int);
} Subject;

void attach(Subject* subject, Observer* observer) {
    subject->observers[subject->count++] = observer;
}

void detach(Subject* subject, Observer* observer) {
    int i;
    for (i = 0; i < subject->count; i++) {
        if (subject->observers[i] == observer) {
            subject->observers[i] = NULL;
            break;
        }
    }
}

void notify(Subject* subject, int value) {
    int i;
    for (i = 0; i < subject->count; i++) {
        if (subject->observers[i] != NULL) {
            subject->observers[i]->update(value);
        }
    }
}

int main() {
    srand(time(0));

    // Create a subject and an observer
    Subject subject = {NULL, 0, attach, detach, notify};
    Observer observer = {updateObserver};

    // Attach the observer to the subject
    subject.attach(&subject, &observer);

    // Create a factory and get an instance
    Factory factory = getFactory();
    Singleton* instance = factory.create;

    // Update the instance value
    instance->value = rand() % 100;

    // Notify the observer of the value change
    subject.notify(&subject, instance->value);

    return 0;
}