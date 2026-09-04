#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instance[count].data = rand() % 100;
        count++;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer *next;
    void (*update)(int);
} Observer;

void attach(Observer **head, Observer *observer) {
    observer->next = *head;
    *head = observer;
}

void detach(Observer **head, Observer *observer) {
    Observer *current = *head;
    Observer *prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                *head = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Observer *head, int data) {
    Observer *current = head;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

// Subject Class
typedef struct Subject {
    Observer *observers;
    void (*attachObserver)(struct Subject*, Observer*);
    void (*detachObserver)(struct Subject*, Observer*);
    void (*notifyObservers)(struct Subject*, int);
} Subject;

void subjectAttach(Subject *subject, Observer *observer) {
    attach(&subject->observers, observer);
}

void subjectDetach(Subject *subject, Observer *observer) {
    detach(&subject->observers, observer);
}

void subjectNotify(Subject *subject, int data) {
    notify(subject->observers, data);
}

int main() {
    srand(time(NULL));

    Observer observer1 = {NULL, NULL};
    Observer observer2 = {NULL, NULL};

    observer1.update = [](int data) {
        printf("Observer 1 received: %d\n", data);
    };

    observer2.update = [](int data) {
        printf("Observer 2 received: %d\n", data);
    };

    Subject subject;
    subject.observers = NULL;
    subject.attachObserver = subjectAttach;
    subject.detachObserver = subjectDetach;
    subject.notifyObservers = subjectNotify;

    subject.attachObserver(&subject, &observer1);
    subject.attachObserver(&subject, &observer2);

    int randomData = getInstance()->data;
    subject.notifyObservers(&subject, randomData);

    subject.detachObserver(&subject, &observer1);
    subject.notifyObservers(&subject, randomData);

    return 0;
}