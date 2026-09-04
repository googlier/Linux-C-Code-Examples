#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_OBJECTS];
    static int count = 0;
    int id = rand() % MAX_OBJECTS;

    if (instances[id].value == 0) {
        instances[id].value = rand();
        count++;
        if (count >= MAX_OBJECTS) {
            printf("Too many instances created\n");
            exit(1);
        }
    }

    return &instances[id];
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int value);
} Observer;

typedef struct Subject {
    int value;
    Observer* observers[MAX_OBJECTS];
    int numObservers;
} Subject;

void attach(Subject* subject, Observer* observer) {
    if (subject->numObservers < MAX_OBJECTS) {
        subject->observers[subject->numObservers++] = observer;
    }
}

void detach(Subject* subject, Observer* observer) {
    int i;
    for (i = 0; i < subject->numObservers; i++) {
        if (subject->observers[i] == observer) {
            subject->observers[i] = subject->observers[--subject->numObservers];
            break;
        }
    }
}

void notify(Subject* subject) {
    for (int i = 0; i < subject->numObservers; i++) {
        subject->observers[i]->update(subject->value);
    }
}

void updateValue(Subject* subject, int newValue) {
    subject->value = newValue;
    notify(subject);
}

// Usage
int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Subject subject;
    subject.value = 0;
    subject.numObservers = 0;

    Observer observer1 = { .update = printf };
    Observer observer2 = { .update = printf };

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    updateValue(&subject, 42);
    updateValue(&subject, 100);

    detach(&subject, &observer1);

    updateValue(&subject, 75);

    return 0;
}