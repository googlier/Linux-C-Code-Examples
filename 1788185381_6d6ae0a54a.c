#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(int);
    Observer* next;
};

struct Subject {
    int value;
    Observer* observers;
};

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* prev = NULL;

    if (current == observer) {
        subject->observers = current->next;
        return;
    }

    while (current != NULL && current != observer) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) return;

    prev->next = current->next;
}

void notify(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(subject->value);
        observer = observer->next;
    }
}

void observerUpdate(int value) {
    printf("Observer received value: %d\n", value);
}

// Problem: Implement a simple publisher-subscriber system where a subject updates
// its value and notifies all observers about the change.

int main() {
    srand(time(0));

    Subject subject = {0, NULL};
    Observer observers[SIZE];

    for (int i = 0; i < SIZE; i++) {
        observers[i].update = observerUpdate;
        observers[i].next = NULL;
        attach(&subject, &observers[i]);
    }

    int i = 0;
    while (1) {
        subject.value = rand() % 100;
        notify(&subject);
        sleep(1);
        i++;
        if (i == 10) break;
    }

    for (int i = 0; i < SIZE; i++) {
        detach(&subject, &observers[i]);
    }

    return 0;
}