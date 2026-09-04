#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern
typedef struct Observer {
    void (*update)(struct Observer *, int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
    void (*attach)(struct Subject *, struct Observer *);
    void (*detach)(struct Subject *, struct Observer *);
    void (*notify)(struct Subject *);
} Subject;

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject *subject, Observer *observer) {
    Observer *current = subject->observers;
    Observer *previous = NULL;
    while (current) {
        if (current == observer) {
            if (previous) {
                previous->next = current->next;
            } else {
                subject->observers = current->next;
            }
            free(observer);
            return;
        }
        previous = current;
        current = current->next;
    }
}

void notify(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer) {
        observer->update(observer, subject->value);
        observer = observer->next;
    }
}

void update(Observer *observer, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {0, NULL, attach, detach, notify};
    Observer observers[5];
    for (int i = 0; i < 5; i++) {
        observers[i].update = update;
        observers[i].next = NULL;
    }

    for (int i = 0; i < 5; i++) {
        attach(&subject, &observers[i]);
    }

    for (int i = 0; i < 10; i++) {
        subject.value = rand() % 100;
        notify(&subject);
    }

    for (int i = 0; i < 5; i++) {
        detach(&subject, &observers[i]);
    }

    return 0;
}