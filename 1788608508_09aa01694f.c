#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int data;
    Observer *observers;
} Subject;

void addObserver(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer) {
        observer->update(subject->data);
        observer = observer->next;
    }
}

void updateObserver(int newData) {
    printf("Received update: %d\n", newData);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};
    Observer observer = {updateObserver, NULL};

    addObserver(&subject, &observer);

    for (int i = 0; i < SIZE; i++) {
        subject.data = rand() % 100;
        notifyObservers(&subject);
    }

    return 0;
}