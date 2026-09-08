#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void notifyObservers(int newData) {
    Observer* current = head;
    while (current != NULL) {
        current->update(newData);
        current = current->next;
    }
}

void addObserver(Observer* newObserver) {
    newObserver->next = head;
    head = newObserver;
}

// Subject Class
typedef struct Subject {
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

Observer* head = NULL;

void attach(Subject* subject, Observer* observer) {
    addObserver(observer);
}

void detach(Subject* subject, Observer* observer) {
    // Implementation of detach is omitted for brevity
}

void notify(Subject* subject) {
    notifyObservers(subject->data);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Subject subject;
    subject.attach = attach;
    subject.detach = detach;
    subject.notify = notify;

    Observer observer1 = { .update = printf, .next = NULL };
    Observer observer2 = { .update = printf, .next = NULL };

    subject.attach(&subject, &observer1);
    subject.attach(&subject, &observer2);

    subject.data = rand() % 100;
    subject.notify(&subject);

    return 0;
}