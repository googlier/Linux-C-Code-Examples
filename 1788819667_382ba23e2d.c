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
    void (*attach)(struct Subject *, struct Observer *);
    void (*detach)(struct Subject *, struct Observer *);
    void (*notify)(struct Subject *, int);
    int state;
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

void notify(Subject *subject, int newState) {
    subject->state = newState;
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, newState);
        observer = observer->next;
    }
}

void update(Observer *observer, int newState) {
    printf("Observer received update: %d\n", newState);
}

int main() {
    srand(time(NULL));
    Subject subject = {NULL, attach, detach, notify, 0};
    Observer observers[3] = {{NULL, update}, {NULL, update}, {NULL, update}};

    for (int i = 0; i < 3; i++) {
        attach(&subject, &observers[i]);
    }

    for (int i = 0; i < 5; i++) {
        int newState = rand() % 100;
        notify(&subject, newState);
        sleep(1);
    }

    for (int i = 0; i < 3; i++) {
        detach(&subject, &observers[i]);
    }

    return 0;
}