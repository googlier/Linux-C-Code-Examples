#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern implementation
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
    int state;
    Observer* observers;
};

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
            free(observer);
            return;
        }
        previous = current;
        current = current->next;
    }
}

void notify(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(current, subject->state);
        current = current->next;
    }
}

void update(Observer* observer, int state) {
    printf("Observer state changed to: %d\n", state);
}

// Singleton pattern implementation
typedef struct Singleton Singleton;

struct Singleton {
    Singleton* instance;
    int value;
};

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
    }
    return instance;
}

// Main function
int main() {
    srand(time(NULL));

    Subject subject;
    subject.attach = attach;
    subject.detach = detach;
    subject.notify = notify;
    subject.state = 0;
    subject.observers = NULL;

    Observer observer1;
    observer1.update = update;
    observer1.next = NULL;

    Observer observer2;
    observer2.update = update;
    observer2.next = NULL;

    subject.attach(&subject, &observer1);
    subject.attach(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        subject.state = rand() % 100;
        subject.notify(&subject);
    }

    detach(&subject, &observer1);
    detach(&subject, &observer2);

    return 0;
}