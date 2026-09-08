#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern implementation
typedef struct Observer {
    void (*update)(int);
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
    if (current == observer) {
        subject->observers = observer->next;
        return;
    }
    while (current->next != observer) {
        current = current->next;
    }
    current->next = observer->next;
}

void notify(Subject *subject) {
    Observer *current = subject->observers;
    while (current != NULL) {
        current->update(subject->state);
        current = current->next;
    }
}

// Problem: Generate a random number between 1 and 100 and notify all observers with the new number

Subject *subject;

void update(Observer *observer, int state) {
    printf("Observer received: %d\n", state);
}

int main() {
    srand(time(NULL));

    subject = (Subject *)malloc(sizeof(Subject));
    subject->state = 0;
    subject->observers = NULL;

    Observer *obs1 = (Observer *)malloc(sizeof(Observer));
    obs1->update = update;
    obs1->next = NULL;
    attach(subject, obs1);

    Observer *obs2 = (Observer *)malloc(sizeof(Observer));
    obs2->update = update;
    obs2->next = NULL;
    attach(subject, obs2);

    for (int i = 0; i < 5; i++) {
        subject->state = rand() % 100 + 1;
        notify(subject);
        sleep(1);
    }

    detach(subject, obs1);
    detach(subject, obs2);

    free(obs1);
    free(obs2);
    free(subject);

    return 0;
}