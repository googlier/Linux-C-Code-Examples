#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(struct Observer *, int);
} Observer;

typedef struct Subject {
    Observer *observers;
    void (*attach)(struct Subject *, Observer *);
    void (*detach)(struct Subject *, Observer *);
    void (*notify)(struct Subject *, int);
} Subject;

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject *subject, Observer *observer) {
    Observer *current = subject->observers;
    Observer *prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject *subject, int value) {
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, value);
        observer = observer->next;
    }
}

void update(Observer *observer, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL, attach, detach, notify};
    Observer observers[5];

    for (int i = 0; i < 5; i++) {
        observers[i].update = update;
        observers[i].next = NULL;
    }

    for (int i = 0; i < 5; i++) {
        attach(&subject, &observers[i]);
    }

    for (int i = 0; i < 10; i++) {
        notify(&subject, rand() % 100);
    }

    for (int i = 0; i < 5; i++) {
        detach(&subject, &observers[i]);
    }

    return 0;
}