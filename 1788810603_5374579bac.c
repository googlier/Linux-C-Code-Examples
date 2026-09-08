#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer *observers;
    int value;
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
            break;
        }
        previous = current;
        current = current->next;
    }
}

void notifyObservers(Subject *subject) {
    Observer *current = subject->observers;
    while (current != NULL) {
        current->update(subject->value);
        current = current->next;
    }
}

void setValue(Subject *subject, int value) {
    subject->value = value;
    notifyObservers(subject);
}

void updateObserver(Observer *observer, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));
    Subject subject;
    subject.observers = NULL;
    subject.value = 0;

    Observer observer1;
    Observer observer2;
    observer1.next = NULL;
    observer2.next = NULL;
    observer1.update = updateObserver;
    observer2.update = updateObserver;

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    setValue(&subject, rand() % 100);

    removeObserver(&subject, &observer1);

    setValue(&subject, rand() % 100);

    return 0;
}