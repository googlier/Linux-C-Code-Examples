#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer *, int);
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
    Observer *prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            free(observer);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject *subject) {
    Observer *observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, subject->state);
        observer = observer->next;
    }
}

void update_observer(Observer *observer, int state) {
    printf("Observer state changed to: %d\n", state);
}

int main() {
    srand(time(NULL));
    Subject *subject = (Subject *)malloc(sizeof(Subject));
    subject->state = 0;
    subject->observers = NULL;

    Observer *observer1 = (Observer *)malloc(sizeof(Observer));
    observer1->update = update_observer;
    observer1->next = NULL;

    Observer *observer2 = (Observer *)malloc(sizeof(Observer));
    observer2->update = update_observer;
    observer2->next = NULL;

    attach(subject, observer1);
    attach(subject, observer2);

    for (int i = 0; i < 5; i++) {
        subject->state = rand() % 100;
        notify(subject);
        sleep(1);
    }

    detach(subject, observer1);
    detach(subject, observer2);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}