#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Observer design pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(struct Observer*);
} Observer;

void updateObserver(Observer* observer) {
    printf("Observer updated with data: %d\n", getSingleton()->data);
}

// Subject interface
typedef struct Subject {
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observer;
    subject->observer = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observer;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observer = current->next;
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
    Observer* current = subject->observer;
    while (current != NULL) {
        current->update(current);
        current = current->next;
    }
}

// Main function
int main() {
    srand(time(NULL));

    Subject subject;
    subject.attach = attach;
    subject.detach = detach;
    subject.notify = notify;
    subject.observer = NULL;

    Observer observer1;
    observer1.update = updateObserver;
    observer1.next = NULL;

    Observer observer2;
    observer2.update = updateObserver;
    observer2.next = NULL;

    subject.attach(&subject, &observer1);
    subject.attach(&subject, &observer2);

    notify(&subject);

    detach(&subject, &observer1);

    notify(&subject);

    return 0;
}