#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
#define MAX_OBSERVERS 10

typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int state;
    Observer *observers;
} Subject;

void addObserver(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void removeObserver(Subject *subject, Observer *observer) {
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

void notifyObservers(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->state);
        observer = observer->next;
    }
}

void setState(Subject *subject, int state) {
    subject->state = state;
    notifyObservers(subject);
}

// Concrete Observer
void printState(int state) {
    printf("State is %d\n", state);
}

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};

    Observer observers[MAX_OBSERVERS];
    for (int i = 0; i < MAX_OBSERVERS; i++) {
        observers[i].update = printState;
        addObserver(&subject, &observers[i]);
    }

    for (int i = 0; i < 5; i++) {
        setState(&subject, rand() % 100);
        sleep(1);
    }

    for (int i = 0; i < MAX_OBSERVERS; i++) {
        removeObserver(&subject, &observers[i]);
    }

    return 0;
}