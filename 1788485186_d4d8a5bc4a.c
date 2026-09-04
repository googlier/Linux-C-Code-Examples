#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCE];
    static int count = 0;
    if (count < MAX_INSTANCE) {
        instance[count].data = rand() % 100;
        count++;
    }
    return &instance[0];
}

// Observer Design Pattern
typedef struct Observer {
    int (*update)(struct Observer*);
    struct Observer* next;
} Observer;

typedef struct Subject {
    int data;
    Observer* observers;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* previous = NULL;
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

void notify(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer);
        observer = observer->next;
    }
}

int observerUpdate(Observer* observer) {
    Subject* subject = (Subject*)((char*)observer - offsetof(Subject, observers));
    printf("Observer updated with data: %d\n", subject->data);
    return 0;
}

int main() {
    srand(time(NULL));
    Subject subject;
    subject.data = 0;
    subject.observers = NULL;

    Observer observer1;
    observer1.update = observerUpdate;
    observer1.next = NULL;

    Observer observer2;
    observer2.update = observerUpdate;
    observer2.next = NULL;

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    subject.data = rand() % 100;
    notify(&subject);

    detach(&subject, &observer1);

    subject.data = rand() % 100;
    notify(&subject);

    return 0;
}