#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int state;
    Observer* observers;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* previous = NULL;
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

void notify(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, subject->state);
        observer = observer->next;
    }
}

void updateObserver(Observer* observer, int state) {
    printf("Observer updated with state: %d\n", state);
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.state = 0;
    subject.observers = NULL;

    Observer observer1;
    observer1.update = updateObserver;
    observer1.next = NULL;

    Observer observer2;
    observer2.update = updateObserver;
    observer2.next = NULL;

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        subject.state = rand() % 100;
        notify(&subject);
    }

    detach(&subject, &observer1);
    detach(&subject, &observer2);

    return 0;
}