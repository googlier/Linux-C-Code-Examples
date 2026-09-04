#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*);
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* observers;
    int value;
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* prev = NULL;

    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(current);
        current = current->next;
    }
}

void update(Observer* observer) {
    printf("Observer updated with value: %d\n", observer->subject->value);
}

// Subject and Observer initialization
Subject* createSubject() {
    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->observers = NULL;
    subject->value = 0;
    subject->attach = attach;
    subject->detach = detach;
    subject->notify = notify;
    return subject;
}

Observer* createObserver(Subject* subject) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->subject = subject;
    observer->update = update;
    observer->next = NULL;
    return observer;
}

int main() {
    srand(time(0));
    Subject* subject = createSubject();
    Observer* observer1 = createObserver(subject);
    Observer* observer2 = createObserver(subject);

    subject->attach(subject, observer1);
    subject->attach(subject, observer2);

    subject->value = rand() % 100;
    subject->notify(subject);

    subject->detach(subject, observer1);

    subject->value = rand() % 100;
    subject->notify(subject);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}