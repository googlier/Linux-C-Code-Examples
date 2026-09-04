#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer *head;
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void detach(Subject *subject, Observer *observer) {
    Observer *current = subject->head;
    Observer *prev = NULL;

    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->head = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject *subject) {
    Observer *current = subject->head;
    while (current != NULL) {
        current->update(rand());
        current = current->next;
    }
}

void update(int value) {
    printf("Value updated to: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL, attach, detach, notify};
    Observer observers[3];
    for (int i = 0; i < 3; i++) {
        observers[i].next = NULL;
        observers[i].update = update;
    }

    attach(&subject, &observers[0]);
    attach(&subject, &observers[1]);
    attach(&subject, &observers[2]);

    notify(&subject);

    detach(&subject, &observers[1]);

    notify(&subject);

    return 0;
}