#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* head;
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->head;
    subject->head = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->head;
    Observer* prev = NULL;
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

void notify(Subject* subject) {
    Observer* current = subject->head;
    while (current != NULL) {
        current->update(rand() % 100);
        current = current->next;
    }
}

void update(int value) {
    printf("Received value: %d\n", value);
}

int main() {
    srand(time(NULL));
    Subject subject;
    subject.head = NULL;
    subject.attach = attach;
    subject.detach = detach;
    subject.notify = notify;

    Observer observer1;
    observer1.update = update;
    observer1.next = NULL;

    Observer observer2;
    observer2.update = update;
    observer2.next = NULL;

    subject.attach(&subject, &observer1);
    subject.attach(&subject, &observer2);

    subject.notify(&subject);

    subject.detach(&subject, &observer1);

    subject.notify(&subject);

    return 0;
}