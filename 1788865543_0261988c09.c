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

void notifyObservers(Subject *subject) {
    Observer *current = subject->observers;
    while (current != NULL) {
        current->update(subject->data);
        current = current->next;
    }
}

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
            break;
        }
        previous = current;
        current = current->next;
    }
}

void updateObserver(int data) {
    printf("Data changed to: %d\n", data);
}

int main() {
    srand(time(0));

    Subject subject;
    subject.data = 0;
    subject.observers = NULL;

    Observer observer1, observer2;
    observer1.update = updateObserver;
    observer2.update = updateObserver;

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    for (int i = 0; i < SIZE; i++) {
        subject.data = rand() % 100;
        notifyObservers(&subject);
        usleep(500000);
    }

    removeObserver(&subject, &observer1);
    removeObserver(&subject, &observer2);

    return 0;
}