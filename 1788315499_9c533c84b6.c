#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

typedef void (*UpdateFunc)(Observer *, int);

struct Observer {
    UpdateFunc update;
    struct Observer *next;
};

struct Subject {
    int state;
    Observer *observers;
};

void attach(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject *subject, Observer *observer) {
    Observer **current = &subject->observers;
    while (*current) {
        if (*current == observer) {
            *current = observer->next;
            break;
        }
        current = &(*current)->next;
    }
}

void notify(Subject *subject, int newState) {
    subject->state = newState;
    Observer *observer = subject->observers;
    while (observer) {
        observer->update(observer, newState);
        observer = observer->next;
    }
}

void updateObserver(Observer *observer, int newState) {
    printf("Observer received state: %d\n", newState);
}

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};
    Observer observer = {updateObserver, NULL};

    attach(&subject, &observer);

    int randomState = rand() % 100;
    notify(&subject, randomState);

    detach(&subject, &observer);

    return 0;
}