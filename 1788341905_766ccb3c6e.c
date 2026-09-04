#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern implementation
#define MAX_SUBSCRIBERS 10

typedef struct {
    void (*update)();
} Observer;

typedef struct {
    Observer observers[MAX_SUBSCRIBERS];
    int count;
} Subject;

void subject_attach(Subject *subject, Observer *observer) {
    if (subject->count < MAX_SUBSCRIBERS) {
        subject->observers[subject->count++] = *observer;
    }
}

void subject_notify(Subject *subject) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i].update();
    }
}

// Problem: Implement a simple publisher-subscriber system that notifies subscribers when a random number is generated

Subject numberSubject;

void numberObserverUpdate() {
    printf("New random number: %d\n", rand() % 100);
}

int main() {
    srand(time(NULL));
    Observer numberObserver = {numberObserverUpdate};
    subject_attach(&numberSubject, &numberObserver);

    for (int i = 0; i < 5; i++) {
        subject_notify(&numberSubject);
        sleep(1);
    }

    return 0;
}