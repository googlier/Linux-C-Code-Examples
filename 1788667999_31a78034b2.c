#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern

typedef struct Observer {
    void (*update)(struct Observer *, int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int data;
    Observer *observers;
} Subject;

void notify_observers(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer) {
        observer->update(observer, subject->data);
        observer = observer->next;
    }
}

void add_observer(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void observer_update(Observer *observer, int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.data = 0;
    subject.observers = NULL;

    Observer observer1;
    observer1.update = observer_update;
    Observer observer2;
    observer2.update = observer_update;

    add_observer(&subject, &observer1);
    add_observer(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        subject.data = rand() % 100;
        notify_observers(&subject);
    }

    return 0;
}