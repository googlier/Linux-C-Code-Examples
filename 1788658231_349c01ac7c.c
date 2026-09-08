#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Design Pattern
#define MAX_OBSERVERS 10

typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer observers[MAX_OBSERVERS];
    int count;
    int state;
} Subject;

void addObserver(Subject *subject, Observer observer) {
    if (subject->count < MAX_OBSERVERS) {
        subject->observers[subject->count++] = observer;
    }
}

void notifyObservers(Subject *subject) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i].update(subject->state);
    }
}

void setState(Subject *subject, int state) {
    subject->state = state;
    notifyObservers(subject);
}

// Concrete Observer
void displayState(int state) {
    printf("State: %d\n", state);
}

int main() {
    srand(time(NULL));
    Subject subject;
    Observer observer = {displayState};
    addObserver(&subject, observer);

    for (int i = 0; i < 5; i++) {
        setState(&subject, rand() % 100);
        usleep(100000); // Sleep for 100ms
    }

    return 0;
}