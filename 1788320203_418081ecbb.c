#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer *, int);
} Observer;

typedef struct Subject {
    int value;
    Observer *observers[10];
    int observer_count;
    void (*notify)(struct Subject *);
} Subject;

void Subject_notify(Subject *subject) {
    for (int i = 0; i < subject->observer_count; i++) {
        subject->observers[i]->update(subject->observers[i], subject->value);
    }
}

void Observer_update(Observer *observer, int value) {
    printf("Observer: Value changed to %d\n", value);
}

void Subject_add_observer(Subject *subject, Observer *observer) {
    subject->observers[subject->observer_count++] = observer;
    subject->notify = Subject_notify;
}

int main() {
    srand(time(NULL));
    Subject subject;
    subject.value = 0;
    subject.observer_count = 0;

    Observer observers[5];
    for (int i = 0; i < 5; i++) {
        observers[i].update = Observer_update;
    }

    for (int i = 0; i < 5; i++) {
        Subject_add_observer(&subject, &observers[i]);
    }

    for (int i = 0; i < 10; i++) {
        subject.value = rand() % 100;
        subject.notify(&subject);
    }

    return 0;
}