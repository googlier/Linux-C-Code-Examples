#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern

typedef struct Observer {
    void (*update)(struct Observer *, int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void addObserver(Subject *subject, Observer *observer) {
    if (subject->observers == NULL) {
        subject->observers = observer;
    } else {
        Observer *current = subject->observers;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = observer;
    }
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
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
}

void notifyObservers(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, subject->value);
        observer = observer->next;
    }
}

void update(Observer *observer, int value) {
    printf("Received value: %d\n", value);
}

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};
    Observer observer1 = {update, NULL};
    Observer observer2 = {update, NULL};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        subject.value = rand() % 100;
        notifyObservers(&subject);
        sleep(1);
    }

    removeObserver(&subject, &observer1);
    removeObserver(&subject, &observer2);

    return 0;
}