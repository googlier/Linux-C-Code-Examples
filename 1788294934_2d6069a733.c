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

void update(Subject *subject, int state) {
    subject->state = state;
    Observer *observer = subject->observers;
    while (observer != NULL) {
        printf("Observer %d received state: %d\n", observer->id, state);
        observer = observer->next;
    }
}

void addObserver(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void removeObserver(Subject *subject, Observer *observer) {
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

int main() {
    srand(time(NULL));
    Subject subject = {0, NULL};
    Observer observer1 = {1, NULL};
    Observer observer2 = {2, NULL};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    update(&subject, rand() % 100);

    removeObserver(&subject, &observer1);

    update(&subject, rand() % 100);

    return 0;
}