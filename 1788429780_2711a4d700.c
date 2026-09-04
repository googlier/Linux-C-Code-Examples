#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(struct Observer*);
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* firstObserver;
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->firstObserver;
    subject->firstObserver = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->firstObserver;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->firstObserver = current->next;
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
    Observer* current = subject->firstObserver;
    while (current != NULL) {
        current->update(current);
        current = current->next;
    }
}

void update(Observer* observer) {
    printf("Observer updated!\n");
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.firstObserver = NULL;
    subject.attach = attach;
    subject.detach = detach;
    subject.notify = notify;

    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = update;
    observer1->next = NULL;

    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = update;
    observer2->next = NULL;

    subject.attach(&subject, observer1);
    subject.attach(&subject, observer2);

    subject.notify(&subject);

    subject.detach(&subject, observer1);
    subject.notify(&subject);

    free(observer1);
    free(observer2);

    return 0;
}