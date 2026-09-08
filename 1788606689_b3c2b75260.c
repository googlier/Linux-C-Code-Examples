#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int state;
    Observer* observers;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void removeObserver(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* prev = NULL;

    if (current == observer) {
        subject->observers = current->next;
        free(current);
        return;
    }

    while (current != NULL && current != observer) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) {
        return;
    }

    prev->next = current->next;
    free(current);
}

void notifyObservers(Subject* subject, int newState) {
    Observer* current = subject->observers;

    while (current != NULL) {
        current->update(current, newState);
        current = current->next;
    }
}

void observerUpdate(Observer* observer, int newState) {
    printf("Observer updated with state: %d\n", newState);
}

int main() {
    Subject subject = {0, NULL};
    Observer observers[3];

    for (int i = 0; i < 3; i++) {
        observers[i].update = observerUpdate;
        observers[i].next = NULL;
        addObserver(&subject, &observers[i]);
    }

    subject.state = 10;
    notifyObservers(&subject, subject.state);

    for (int i = 0; i < 3; i++) {
        removeObserver(&subject, &observers[i]);
    }

    return 0;
}