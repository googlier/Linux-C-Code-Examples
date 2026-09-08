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

void setValue(Subject *subject, int value) {
    subject->value = value;
    notifyObservers(subject);
}

// Concrete Observer
void printValue(int value) {
    printf("Value is %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.value = 0;
    subject.observers = NULL;

    Observer observer;
    observer.update = printValue;

    addObserver(&subject, &observer);

    for (int i = 0; i < 10; i++) {
        setValue(&subject, rand() % 100);
    }

    return 0;
}