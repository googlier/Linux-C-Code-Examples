#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(void);
} Observer;

typedef struct Subject {
    Observer *head;
    void (*attach)(struct Subject *, Observer *);
    void (*detach)(struct Subject *, Observer *);
    void (*notify)(struct Subject *);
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
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject *subject) {
    Observer *current = subject->head;
    while (current != NULL) {
        current->update();
        current = current->next;
    }
}

// Concrete Subject
typedef struct ConcreteSubject {
    Subject subject;
    int state;
} ConcreteSubject;

void updateConcreteSubjectState(ConcreteSubject *subject, int state) {
    subject->state = state;
    notify(&subject->subject);
}

// Concrete Observer
typedef struct ConcreteObserver {
    Observer observer;
    ConcreteSubject *subject;
} ConcreteObserver;

void update(Observer *observer) {
    ConcreteObserver *concreteObserver = (ConcreteObserver *)observer;
    printf("Observer: State changed to %d\n", concreteObserver->subject->state);
}

// Main Function
int main() {
    srand(time(NULL));

    ConcreteSubject subject;
    subject.subject.attach = attach;
    subject.subject.detach = detach;
    subject.subject.notify = notify;
    subject.state = 0;

    ConcreteObserver observer1;
    observer1.observer.update = update;
    observer1.subject = &subject;

    ConcreteObserver observer2;
    observer2.observer.update = update;
    observer2.subject = &subject;

    subject.subject.attach(&subject.subject, &observer1.observer);
    subject.subject.attach(&subject.subject, &observer2.observer);

    int new_state = rand() % 100;
    updateConcreteSubjectState(&subject, new_state);

    subject.subject.detach(&subject.subject, &observer1.observer);

    new_state = rand() % 100;
    updateConcreteSubjectState(&subject, new_state);

    return 0;
}