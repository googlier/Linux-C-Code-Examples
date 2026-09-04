#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(struct Observer*, int);
} Observer;

typedef struct Subject {
    Observer* head;
    void (*attach)(struct Subject*, struct Observer*);
    void (*detach)(struct Subject*, struct Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->head;
    Observer* previous = NULL;

    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject->head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
}

void notify(Subject* subject) {
    Observer* current = subject->head;
    while (current != NULL) {
        current->update(current, rand() % 100);
        current = current->next;
    }
}

// Subject Implementation
Subject* createSubject() {
    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->head = NULL;
    subject->attach = attach;
    subject->detach = detach;
    subject->notify = notify;
    return subject;
}

// Observer Implementation
Observer* createObserver(void (*updateFunc)(Observer*, int)) {
    Observer* observer = (Observer*)malloc(sizeof(Observer));
    observer->next = NULL;
    observer->update = updateFunc;
    return observer;
}

void printUpdate(Observer* observer, int value) {
    printf("Observer received value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject* subject = createSubject();
    Observer* observer1 = createObserver(printUpdate);
    Observer* observer2 = createObserver(printUpdate);

    subject->attach(subject, observer1);
    subject->attach(subject, observer2);

    subject->notify(subject);

    subject->detach(subject, observer1);

    subject->notify(subject);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}