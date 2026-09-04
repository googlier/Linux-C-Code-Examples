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
    Observer *observer = subject->observers;
    while (observer) {
        observer->update(subject->value);
        observer = observer->next;
    }
}

void updateObserver(Observer *observer, int value) {
    printf("Observer received: %d\n", value);
}

int main() {
    srand(time(0));

    Subject subject;
    subject.value = 0;
    subject.observers = NULL;

    Observer observers[5];
    for (int i = 0; i < 5; i++) {
        observers[i].update = updateObserver;
        addObserver(&subject, &observers[i]);
    }

    for (int i = 0; i < 10; i++) {
        subject.value = rand() % 100;
        notifyObservers(&subject);
        sleep(1);
    }

    return 0;
}