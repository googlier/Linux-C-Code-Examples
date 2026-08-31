#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int value);
} Observer;

typedef struct Subject {
    Observer *observers;
    int state;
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
        current->update(subject->state);
        current = current->next;
    }
}

void updateObserver(int value) {
    printf("Observer received value: %d\n", value);
}

// Subject
void setState(Subject *subject, int state) {
    subject->state = state;
    notifyObservers(subject);
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL, 0};
    Observer observer1 = {NULL, updateObserver};
    Observer observer2 = {NULL, updateObserver};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        setState(&subject, rand() % 100);
        sleep(1);
    }

    removeObserver(&subject, &observer1);
    removeObserver(&subject, &observer2);

    return 0;
}