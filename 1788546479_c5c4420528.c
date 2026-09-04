#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

void notifyObservers(Observer *observers, int value) {
    while (observers) {
        observers->update(value);
        observers = observers->next;
    }
}

// Subject
typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject *subject, Observer *observer) {
    Observer *current = subject->observers;
    Observer *previous = NULL;

    if (current == observer) {
        subject->observers = current->next;
        return;
    }

    while (current && current != observer) {
        previous = current;
        current = current->next;
    }

    if (current) {
        previous->next = current->next;
    }
}

void setValue(Subject *subject, int value) {
    subject->value = value;
    notifyObservers(subject->observers, value);
}

// Concrete Observer
void printValue(int value) {
    printf("Current value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL};
    Observer observer1 = {printValue, NULL};
    Observer observer2 = {printValue, NULL};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    setValue(&subject, rand() % SIZE);

    detach(&subject, &observer1);

    setValue(&subject, rand() % SIZE);

    return 0;
}