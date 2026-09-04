#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    int id;
    struct Observer *next;
} Observer;

typedef struct Subject {
    int state;
    Observer *observers;
} Subject;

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
            break;
        }
        previous = current;
        current = current->next;
    }
}

void notify(Subject *subject) {
    Observer *current = subject->observers;
    while (current != NULL) {
        printf("Observer %d notified of state change: %d\n", current->id, subject->state);
        current = current->next;
    }
}

// Problem: Simulate a system where observers can subscribe to a subject and be notified of state changes
int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};
    Observer observers[5];
    for (int i = 0; i < 5; i++) {
        observers[i].id = i + 1;
        attach(&subject, &observers[i]);
    }

    for (int i = 0; i < 10; i++) {
        subject.state = rand() % 100;
        notify(&subject);
        sleep(1);
    }

    for (int i = 0; i < 5; i++) {
        detach(&subject, &observers[i]);
    }

    return 0;
}