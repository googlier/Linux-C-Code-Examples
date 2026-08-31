#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern implementation
#define MAX_OBSERVERS 10

typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int value;
    Observer *observers[MAX_OBSERVERS];
    int observer_count;
} Subject;

void addObserver(Subject *subject, Observer *observer) {
    if (subject->observer_count < MAX_OBSERVERS) {
        subject->observers[subject->observer_count++] = observer;
    }
}

void notifyObservers(Subject *subject) {
    for (int i = 0; i < subject->observer_count; i++) {
        subject->observers[i]->update(subject->value);
    }
}

void updateObserver(int newValue) {
    printf("Observer received value: %d\n", newValue);
}

// Problem: Implement a program that updates multiple observers with a random value between 1 and 100

int main() {
    srand(time(NULL));

    Subject subject = {0, {NULL}, 0};
    Observer observers[5];

    for (int i = 0; i < 5; i++) {
        observers[i].update = updateObserver;
        addObserver(&subject, &observers[i]);
    }

    for (int i = 0; i < 10; i++) {
        subject.value = rand() % 100 + 1;
        notifyObservers(&subject);
    }

    return 0;
}