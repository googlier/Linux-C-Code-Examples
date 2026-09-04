#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void addObserver(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject *subject) {
    Observer *current = subject->observers;
    while (current != NULL) {
        current->update(subject->value);
        current = current->next;
    }
}

void updateObserver(Observer *observer, int value) {
    printf("Observer received value: %d\n", value);
}

// Problem: Implement a simple random number generator that notifies observers when a new random number is generated.

int main() {
    srand(time(0));

    Subject subject = {0, NULL};
    Observer observer = {updateObserver, NULL};

    addObserver(&subject, &observer);

    for (int i = 0; i < 10; i++) {
        subject.value = rand() % 100;
        notifyObservers(&subject);
        sleep(1);
    }

    return 0;
}