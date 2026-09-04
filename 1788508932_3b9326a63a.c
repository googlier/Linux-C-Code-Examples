#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCES) {
        instance.instance_count++;
        instance.data = rand();
    }
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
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
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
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
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(subject->data);
        current = current->next;
    }
}

void observer_update(int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.data = 0;
    subject.observers = NULL;

    Observer observer;
    observer.update = observer_update;

    attach(&subject, &observer);

    Singleton* singleton = getSingletonInstance();
    printf("Singleton data: %d\n", singleton->data);

    subject.data = rand();
    notify(&subject);

    detach(&subject, &observer);

    return 0;
}