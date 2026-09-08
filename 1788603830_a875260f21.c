#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Observer pattern
typedef struct Observer {
    int data;
    struct Observer *next;
} Observer;

typedef struct Subject {
    Observer *observers;
    int data;
} Subject;

void updateObserver(Observer *observer, int newData) {
    observer->data = newData;
}

void notifyObservers(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer != NULL) {
        updateObserver(observer, subject->data);
        observer = observer->next;
    }
}

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject *subject, Observer *observer) {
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
            return;
        }
        previous = current;
        current = current->next;
    }
}

void subjectSetData(Subject *subject, int data) {
    subject->data = data;
    notifyObservers(subject);
}

int main() {
    srand(time(0));
    Subject subject = {NULL, 0};
    Observer observers[SIZE];

    for (int i = 0; i < SIZE; i++) {
        observers[i].data = i * 10;
        attach(&subject, &observers[i]);
    }

    for (int i = 0; i < 5; i++) {
        int newData = rand() % 100;
        subjectSetData(&subject, newData);
        printf("Subject data updated to %d\n", newData);
    }

    for (int i = 0; i < SIZE; i++) {
        detach(&subject, &observers[i]);
    }

    return 0;
}