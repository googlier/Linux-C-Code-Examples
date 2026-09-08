#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % MAX;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)();
} Factory;

Factory* getFactory() {
    static Factory factory = {
        .create = getInstance
    };
    return &factory;
}

// Observer Design Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
    Observer* next;
};

struct Subject {
    void (*attach)(Subject*, Observer*);
    void (*detach)(Subject*, Observer*);
    void (*notify)(Subject*);
    int data;
    Observer* observers;
};

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* prev = NULL;
    while (current) {
        if (current == observer) {
            if (prev) {
                prev->next = current->next;
            } else {
                subject->observers = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject* subject) {
    Observer* current = subject->observers;
    while (current) {
        current->update(current, subject->data);
        current = current->next;
    }
}

void update(Observer* observer, int data) {
    printf("Observer received data: %d\n", data);
}

int main() {
    srand(time(NULL));

    Factory* factory = getFactory();
    Singleton* singleton = factory->create();

    Subject subject = {0};
    Observer observer = {0, NULL, attach, detach, notify, 0, NULL};
    observer.update = update;

    attach(&subject, &observer);

    subject.data = singleton->data;
    notify(&subject);

    return 0;
}