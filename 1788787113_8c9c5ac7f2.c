#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int);
} Observer;

void attach(Observer **head, Observer *newObserver) {
    newObserver->next = *head;
    *head = newObserver;
}

void notifyObservers(Observer *head, int value) {
    while (head != NULL) {
        head->update(value);
        head = head->next;
    }
}

// Subject
typedef struct Subject {
    Observer *observers;
    int state;
} Subject;

void setState(Subject *subject, int newState) {
    subject->state = newState;
    notifyObservers(subject->observers, newState);
}

// Concrete Observer
void displayState(int value) {
    printf("Current state: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.observers = NULL;
    subject.state = 0;

    Observer observer1;
    observer1.update = displayState;

    Observer observer2;
    observer2.update = displayState;

    attach(&subject.observers, &observer1);
    attach(&subject.observers, &observer2);

    for (int i = 0; i < 10; i++) {
        int newState = rand() % 100;
        setState(&subject, newState);
        sleep(1);
    }

    return 0;
}