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
    void (*attach)(Observer *, int);
    void (*detach)(Observer *, int);
    void (*notify)(int);
} Subject;

void attach(Observer *observer, Subject *subject) {
    observer->next = subject->head;
    subject->head = observer;
}

void detach(Observer *observer, Subject *subject) {
    Observer *current = subject->head;
    Observer *previous = NULL;

    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject->head = current->next;
            } else {
                previous->next = current->next;
            }
            free(observer);
            return;
        }
        previous = current;
        current = current->next;
    }
}

void notify(Subject *subject, int data) {
    Observer *observer = subject->head;
    while (observer != NULL) {
        observer->update(data);
        observer = observer->next;
    }
}

// Subject implementation
Subject *create_subject() {
    Subject *subject = (Subject *)malloc(sizeof(Subject));
    subject->head = NULL;
    subject->attach = attach;
    subject->detach = detach;
    subject->notify = notify;
    return subject;
}

// Observer implementation
Observer *create_observer(void (*update_func)(int)) {
    Observer *observer = (Observer *)malloc(sizeof(Observer));
    observer->next = NULL;
    observer->update = update_func;
    return observer;
}

// Update function for observers
void update_observer(int data) {
    printf("Received data: %d\n", data);
}

int main() {
    srand(time(NULL));

    Subject *subject = create_subject();
    Observer *observer1 = create_observer(update_observer);
    Observer *observer2 = create_observer(update_observer);

    subject->attach(observer1, subject);
    subject->attach(observer2, subject);

    int random_data = rand() % 100;
    subject->notify(subject, random_data);

    subject->detach(observer1, subject);
    subject->detach(observer2, subject);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}