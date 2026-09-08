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
    int data;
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
        subject->observers[i]->update(subject->data);
    }
}

void observerUpdate(Observer *observer, int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    srand(time(NULL));

    Subject subject = {0};
    Observer observers[MAX_OBSERVERS];

    for (int i = 0; i < MAX_OBSERVERS; i++) {
        observers[i].update = observerUpdate;
        addObserver(&subject, &observers[i]);
    }

    for (int i = 0; i < 5; i++) {
        subject.data = rand() % 100;
        notifyObservers(&subject);
        sleep(1);
    }

    return 0;
}