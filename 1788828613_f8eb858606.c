#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int state;
    Observer *head;
} Subject;

void addObserver(Subject *subject, Observer *observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void notifyObservers(Subject *subject) {
    Observer *current = subject->head;
    while (current) {
        current->update(subject->state);
        current = current->next;
    }
}

void Subject_update(Subject *subject, int newState) {
    subject->state = newState;
    notifyObservers(subject);
}

void Observer_update(Observer *observer, int state) {
    printf("Observer received update: %d\n", state);
}

int main() {
    srand(time(0));

    Subject subject = {0, NULL};
    Observer observers[5];

    for (int i = 0; i < 5; i++) {
        observers[i].update = Observer_update;
        addObserver(&subject, &observers[i]);
    }

    for (int i = 0; i < 5; i++) {
        Subject_update(&subject, rand() % 100);
        usleep(rand() % 100000);
    }

    return 0;
}